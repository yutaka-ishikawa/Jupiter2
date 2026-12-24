#!/usr/bin/env python3
"""Wire the Jupiter2 Linux DTB to the OP-TEE channels in its OpenSBI DTB."""

import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile


def nodes(node, path='/'):
    yield path, node
    for name, child in node.children.items():
        yield from nodes(child, path.rstrip('/') + '/' + name)


def remove_captured_initrd(data, root):
    chosen = root.children.get('chosen')
    if chosen is None:
        return data, False
    start = chosen.props.get('linux,initrd-start', b'')
    end = chosen.props.get('linux,initrd-end', b'')
    if len(start) != len(end) or len(start) not in (4, 8):
        return data, False
    base = int.from_bytes(start, 'big')
    size = int.from_bytes(end, 'big') - base
    if size <= 0:
        return data, False

    _, total, structure, strings, offset = struct.unpack_from('>5I', data)
    limit = min(total, structure, strings)
    if offset < 40 or offset % 8:
        raise ValueError('invalid FDT reservation map offset')
    entries = []
    for pos in range(offset, limit - 15, 16):
        entry = struct.unpack_from('>QQ', data, pos)
        if entry == (0, 0):
            break
        entries.append(entry)
    else:
        raise ValueError('unterminated FDT reservation map')

    if entries.count((base, size)) != 1:
        return data, False
    entries.remove((base, size))
    # Keep all FDT block offsets unchanged and clear the old tail.
    updated = b''.join(struct.pack('>QQ', *entry) for entry in entries) + bytes(32)
    return data[:offset] + updated + data[pos + 16:], True


def redundant_rcpu_reservation(root):
    reserved = root.children.get('reserved-memory')
    if reserved is None:
        return None
    if (reserved.props.get('#address-cells') != struct.pack('>I', 2)
            or reserved.props.get('#size-cells') != struct.pack('>I', 2)
            or reserved.props.get('ranges') != b''):
        return None
    names = ('mmode_resv5@1,800000', 'rcpu1_runtime@100800000', 'rcpu1_heap@100a00000')
    for name, base, size in zip(names, (0x100800000, 0x100800000, 0x100a00000),
                                (0x400000, 0x200000, 0x200000)):
        node = reserved.children.get(name)
        if (node is None or node.props.get('reg') != struct.pack('>QQ', base, size)
                or node.props.get('no-map') != b''
                or node.props.get('status', b'okay\0') not in (b'okay\0', b'ok\0')):
            return None

    aggregate = reserved.children[names[0]]
    if aggregate.children or set(aggregate.props) - {'reg', 'no-map', 'phandle', 'linux,phandle', 'status'}:
        return None
    handles = {aggregate.props[key] for key in ('phandle', 'linux,phandle') if key in aggregate.props}
    path = f'/reserved-memory/{names[0]}'
    for _, node in nodes(root):
        for name, value in node.props.items():
            if value == path.encode() + b'\0':
                return None
            if name in ('memory-region', 'iommu-addresses') and len(value) % 4 == 0:
                if any(cell in handles for cell, in struct.iter_unpack('>4s', value)):
                    return None
    return path


def prepare(opensbi_dtb, linux_dtb, output):
    fit = runpy.run_path(str(Path(__file__).with_name('build-jupiter2-ram-boot-image.py')))
    firmware = opensbi_dtb.read_bytes()
    fit['validate_optee_dtb'](firmware)
    root, _ = fit['parse_fdt'](firmware)
    dispatcher = root.children['chosen'].children['sbi-mpxy-opteed']
    firmware_reserved = root.children.get('reserved-memory')
    optee_reserved = {name: child.props['reg']
                      for name, child in firmware_reserved.children.items()
                      if name.startswith(('optee-core@', 'optee-shm@'))} if firmware_reserved else {}
    channels = [cell for cell, in struct.iter_unpack(
        '>I', dispatcher.props['riscv,sbi-mpxy-channel-id'])]
    if len(channels) != 16 or len(set(channels)) != 16:
        raise ValueError('expected 16 distinct OP-TEE channels in hart order')

    data = linux_dtb.read_bytes()
    root, _ = fit['parse_fdt'](data)
    epm = 'epm@160000000'
    if firmware_reserved and epm in firmware_reserved.children:
        props = firmware_reserved.children[epm].props
        if (props.get('reg') != struct.pack('>QQ', 0x160000000, 0x10000000)
                or props.get('no-map') != b'' or 'reusable' in props
                or props.get('status', b'okay\0') not in (b'okay\0', b'ok\0')):
            raise ValueError('invalid firmware EPM reservation')
        banks = [node.props.get('reg') for node in root.children.values()
                 if node.props.get('device_type') == b'memory\0']
        if banks != [struct.pack('>QQ', 0x102000000, 0x7fe000000)]:
            raise ValueError('EPM requires the captured 32 GiB Jupiter2 RAM layout')
        reserved = root.children.get('reserved-memory')
        for child in reserved.children.values() if reserved else ():
            for base, size in struct.iter_unpack('>QQ', child.props.get('alloc-ranges', b'')):
                if base < 0x170000000 and base + size > 0x160000000:
                    raise ValueError(f'EPM overlaps {child.name} alloc-ranges')
        optee_reserved[epm] = props['reg']
    mailboxes = [(path, node) for path, node in nodes(root)
                 if b'riscv,sbi-mpxy-mbox' in node.props.get('compatible', b'').split(b'\0')
                 and node.props.get('status', b'okay\0') in (b'okay\0', b'ok\0')]
    if len(mailboxes) != 1:
        raise ValueError('Linux DTB must contain exactly one enabled SBI MPXY mailbox')
    mailbox_path, mailbox = mailboxes[0]
    if mailbox.props.get('#mbox-cells') != struct.pack('>I', 2):
        raise ValueError('Linux MPXY mailbox must use two argument cells')
    handle = mailbox.props.get('phandle', mailbox.props.get('linux,phandle'))
    add_handle = handle is None
    if add_handle:
        handles = [int.from_bytes(node.props[prop], 'big') for _, node in nodes(root)
                   for prop in ('phandle', 'linux,phandle') if prop in node.props]
        next_handle = max(handles, default=0) + 1
        if next_handle >= 0xffffffff:
            raise ValueError('no free Linux DT phandle')
        handle = struct.pack('>I', next_handle)
    if len(handle) != 4 or not int.from_bytes(handle, 'big'):
        raise ValueError('Linux MPXY mailbox requires a valid phandle')
    if any(b'linaro,optee-tz' in node.props.get('compatible', b'').split(b'\0')
           for _, node in nodes(root)):
        raise ValueError('Linux DTB already contains an OP-TEE node')

    ftpm_nodes = [path for path, node in nodes(root)
                  if b'microsoft,ftpm' in node.props.get('compatible', b'').split(b'\0')]
    if len(ftpm_nodes) > 1:
        raise ValueError('Linux DTB contains multiple fTPM nodes')
    if not ftpm_nodes and 'tpm' in root.children:
        raise ValueError('Linux DTB already uses /tpm for another device')

    data, captured_initrd = remove_captured_initrd(data, root)
    if epm in optee_reserved:
        offset = struct.unpack_from('>I', data, 16)[0]
        while True:
            base, length = struct.unpack_from('>QQ', data, offset)
            if not base and not length:
                break
            if base < 0x170000000 and base + length > 0x160000000:
                raise ValueError('EPM overlaps a Linux DTB memreserve entry')
            offset += 16
    redundant_reservation = redundant_rcpu_reservation(root)

    with tempfile.TemporaryDirectory(dir=output.parent) as directory:
        staged = Path(directory) / 'linux.dtb'
        staged.write_bytes(data)

        def edit(options, *arguments):
            subprocess.run(['fdtput', *options, str(staged), *arguments], check=True)

        if captured_initrd:
            edit(['-d'], '/chosen', 'linux,initrd-start', 'linux,initrd-end')
        if redundant_reservation:
            edit(['-r'], redundant_reservation)

        if optee_reserved:
            reserved = root.children.get('reserved-memory')
            if reserved is None:
                edit(['-c'], '/reserved-memory')
                for prop in ('#address-cells', '#size-cells'):
                    edit(['-t', 'x'], '/reserved-memory', prop, '2')
                edit([], '/reserved-memory', 'ranges')
            elif (reserved.props.get('#address-cells') != struct.pack('>I', 2)
                  or reserved.props.get('#size-cells') != struct.pack('>I', 2)
                  or reserved.props.get('ranges') != b''):
                raise ValueError('expected identity-mapped Linux reserved-memory with 64-bit cells')
            for name, reg in optee_reserved.items():
                start, size = struct.unpack('>QQ', reg)
                for existing in reserved.children.values() if reserved else ():
                    for base, length in struct.iter_unpack('>QQ', existing.props.get('reg', b'')):
                        if start < base + length and base < start + size:
                            raise ValueError(f'{name} overlaps Linux reservation {existing.name}')
                path = f'/reserved-memory/{name}'
                edit(['-c'], path)
                edit(['-t', 'x'], path, 'reg',
                     *(f'{cell:x}' for cell in struct.unpack('>IIII', reg)))
                edit([], path, 'no-map')
        if add_handle:
            edit(['-t', 'x'], mailbox_path, 'phandle', handle.hex())
        edit(['-p', '-c'], '/firmware/optee')
        edit(['-t', 's'], '/firmware/optee', 'compatible', 'linaro,optee-tz')
        edit(['-t', 's'], '/firmware/optee', 'method', 'smc')
        edit(['-t', 'x'], '/firmware/optee', 'mboxes',
             *(cell for channel in channels for cell in (handle.hex(), f'{channel:x}', '2')))
        if ftpm_nodes:
            edit(['-t', 's'], ftpm_nodes[0], 'status', 'okay')
        else:
            edit(['-c'], '/tpm')
            edit(['-t', 's'], '/tpm', 'compatible', 'microsoft,ftpm')
        output.hardlink_to(staged)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('opensbi_dtb', type=Path)
    parser.add_argument('linux_dtb', type=Path)
    parser.add_argument('output', type=Path)
    args = parser.parse_args()
    try:
        prepare(args.opensbi_dtb, args.linux_dtb, args.output)
    except (OSError, ValueError, KeyError, struct.error, subprocess.CalledProcessError) as exc:
        parser.exit(1, f'ERROR: {exc}\n')


if __name__ == '__main__':
    main()

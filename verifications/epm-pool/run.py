"""Run on a K3 Linux guest. Final verdict requires independent UART review."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import signal
import subprocess as sp
import time
from contextlib import ExitStack


def check(ok, message):
    if not ok:
        raise RuntimeError(message)


def timeout(*_):
    raise TimeoutError("guest timeout, inspect PMP state before restarting")


def start(stack, label, *cmd):
    print("BEGIN", label, *cmd, flush=True)
    proc = stack.enter_context(sp.Popen(cmd, stdin=sp.PIPE, stdout=sp.PIPE,
                                        text=True))
    stack.callback(proc.kill)
    return proc


def until(proc, pattern):
    for line in proc.stdout:
        print(line, end="", flush=True)
        match = re.fullmatch(pattern, line.strip())
        if match:
            return match
    return None


def finish(proc, expected=0):
    output = proc.stdout.read()
    print(output, end="", flush=True)
    status = proc.wait()
    print("EXIT", proc.pid, status, flush=True)
    check(status == expected, f"expected exit {expected}, got {status}")
    return output


def hold(stack, name, reject=False):
    proc = start(stack, name, "./runner", "eapp", "eyrie-rt", "loader.bin",
                 "--hold")
    ready = until(proc, "FINALIZED")
    check(bool(ready) != reject, f"{name}: unexpected init outcome")
    if reject:
        finish(proc, 10)
        return None
    return proc


def release(proc):
    print("RUN", proc.pid, flush=True)
    proc.stdin.write("R")
    proc.stdin.flush()
    finish(proc)


def tls(stack, reject):
    server = start(stack, "server", "./host", "server", "0", "cert.pem",
                   "key.pem", "1024", "100")
    port = until(server, r"Listening (\d+)")
    if reject:
        check(not port, "unexpected server success")
        finish(server, 1)
        print("CLIENT NOT REACHED")
        return
    check(port, "server failed before Listening")
    client = start(stack, "client", "./host", "client", port[1], "cert.pem",
                   "localhost", "1024", "100")
    check("Bandwidth:" in finish(client), "missing client report")
    check(re.search(r"^server .*size=1024 count=100$", finish(server), re.M),
          "incorrect server report")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=["baseline", "pool"], required=True)
    parser.add_argument("case", choices=["R1", "R2", "R3", "R4"])
    parser.add_argument("--tls", type=Path)
    args = parser.parse_args()
    old = args.mode == "baseline"
    files = ["eyrie-rt", "loader.bin"]
    if args.case in ("R3", "R4"):
        check(args.tls, "specify --tls DIR")
        os.chdir(args.tls)
        files.append("tls_sample.eapp")
        if args.case == "R4":
            files.extend(["host", "cert.pem"])
        else:
            files.append(Path(__file__).resolve().with_name("baseline"))
    else:
        os.chdir(Path(__file__).resolve().parent)
        files += ["runner", "eapp"]
    clock = Path("/epm-clock")
    if args.case == "R4" and clock.exists():
        before = int(time.time())
        time.clock_settime(time.CLOCK_REALTIME, int(clock.read_text()))
        print(f"QEMU CLOCK before={before} after={int(time.time())}", flush=True)
    print("BOOT", Path("/proc/sys/kernel/random/boot_id").read_text().strip())
    for name in files:
        print(hashlib.sha256(Path(name).read_bytes()).hexdigest(), name)
    check(Path("/dev/keystone_enclave").is_char_device(), "missing Keystone driver")
    signal.signal(signal.SIGALRM, timeout)
    signal.alarm(180)
    print("BEGIN", args.mode, args.case, flush=True)
    with ExitStack() as stack:
        if args.case == "R1":
            for name in ("A", "B"):
                release(hold(stack, name))
        elif args.case == "R2":
            a = hold(stack, "A")
            b = hold(stack, "B", old)
            release(a)
            if b:
                release(b)
            release(hold(stack, "B-retry"))
        elif args.case == "R3":
            probe = Path(__file__).resolve().with_name("baseline")
            finish(start(stack, "TLS-init", str(probe), "tls_sample.eapp",
                         "eyrie-rt", "loader.bin"), 10 if old else 0)
        else:
            tls(stack, old)
            if not old:
                tls(stack, False)
    signal.alarm(0)
    print(f"END {args.case} PENDING UART AND KERNEL REVIEW")


if __name__ == "__main__":
    main()

**English** | [日本語](../ja/milkv-jupiter2-uart.md)

<a id="milk-v-jupiter2のuart接続とpc側コンソール操作"></a>

# Milk-V Jupiter2 UART connection and PC console operation

Updated: 2026-11-20 (JST). SpacemiT K3 equipped Mirk-V Jupiter2 SBC.
Please check that you can read the boot log from PC before testing the new kernel and stop U-Boot by key input.
Jupiter(K1/M1), Jupiter2 NX, Dev Kit

<a id="1-接続に使うもの"></a>

## 1. What to use for connection

- Serial terminal software for PC and its OS.
- USB–TTL UART conversion adapter to fit the UART signal voltage of the substrate.
- Cables that can connect TX/RX/GND.
- Normal power for Jupiter2 main unit.

**UART connects to the terminal on the board. It is not an operation to insert a USB cable into the DRD Type-C terminal for writing.**
USB-RS-232 converter is not connected directly to TTL UART.
The specification is confirmed because the TX signal is not limited to the same voltage even if the power output of the USB adapter is 3.3 V.

Milk-V Official[Quick Start](https://milkv.io/docs/jupiter2/getting-started/quick-start)''
[K3 Pico-ITX User Guide](https://cdn-resource.spacemit.com/file/product/K3/k3_pico_ug_en.pdf), , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , ,
UART connection is available in clause 3.2 and 5.2.
16 UART pin header
This is the position number in the figure, not the pin number of the UART connector.

<a id="2-配線する"></a>

## 2. RECRUIT

Wiring the USB-UART adapter with the power off by shutdown of Jupiter2.
[Related Guide Connection Photos](https://docs.bit-brick.com/assets/images/signal00-e593ea4700d0665370045c021d141f49.png)
TX, RX, and GND are shown in the photo.

| Jupiter2 , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , , | USB – UART Adapter Side |
| --- | --- |
| TX (Send from Substrate) | RX/RXD (received on PC side) |
| RX (received on board) | TX/TXD (transmission from PC side) |
| GND | GND |

TX and RX connect cross-connected, GND is common.
**The VCC/5V/3V3 power supply cable of the adapter is not connected. The main unit is normally powered from the power supply.**
The polarized line color is different for each product, so check the signal name instead of the color.

The left and right of the terminal changes in the direction of the board. In the board revision, which differs from the photo, check with the material of the revision.
The UART description of the public guide cannot confirm the signal voltage. Therefore, the data is not determined by the 3.3 V.
Conform the voltage with the specification of the circuit diagram, manufacturer information and adapter of the target substrate before connecting.
Do not connect to another UART or EC UART on FPC.

<a id="3-pc側ソフトと通信設定"></a>

## 3. PC-side software and communication settings

| RECRUIT | Configure |
| --- | --- |
| Speed | 115200 bps |
| Data Length | 8 bit |
| Paris | } else { |
| Stop bit | 1 bit |
| Hardware Flow Control (RTS/CTS) | } else { |
| Software Flow Control (XON/XOFF) | } else { |
| Local Echo | Principle OFF |

The above guide shows the example of MobaXterm and 115200 bps for Windows.
In this book, Linux is picocom, Windows is MobaXterm, macOS uses picocom.

<a id="linuxでpicocomを使う"></a>

### Using picocom on Linux

NEXT**PC**. APT and DNF use only one OS.

```bash
# Ubuntu / Debian系PC
sudo apt-get update
sudo apt-get install -y picocom

# Fedora系PC
sudo dnf install -y picocom
```

Connect the adapter’s USB to PC and check the recognized device.

```bash
ls -l /dev/serial/by-id/
```

Specify the name of the target adapter shown. The following:`実際のアダプター名` rename.
`/dev/serial/by-id/` In the environment where there is no connection, from the kernel log `/dev/ttyUSB0` s `/dev/ttyACM0` Identify etc.
If there is a multiple adapter, it is not judged by the number.

```bash
UART_DEV=/dev/serial/by-id/実際のアダプター名
UART_LOG="$PWD/jupiter2-uart-$(date +%Y%m%d-%H%M%S).log"
sudo picocom --baud 115200 --databits 8 --parity n --stopbits 1 --flow n \
    --logfile "$UART_LOG" "$UART_DEV"
```

Power and start Jupiter2 from the terminal.
Close `Ctrl+A` Press and release `Ctrl+X` Press.
Logs are saved to files on the specified PC. They are managed for work because they contain startup identification information.

If you have access to the device, you don't need to sudo. Check that you don't have the same port.

<a id="windowsでmobaxtermを使う"></a>

### Using MobaXterm on Windows

1. Connect the USB–UART adapter and introduce the driver to the manufacturer if necessary.
2. Check the COM number for the device manager's "Port (COM and LPT)".
3. Open "Session" → "Serial" in MobaXterm.
4. Select the COM number and set the speed to 115200.
5. Connect to the 8N1 flow control of the table above.
6. Select the destination by the log storage function of the terminal and start the main body.

Tera Term and PuTTY can be connected with the same COM number and communication settings.
The COM number confirms the actual adapter and does not fix it to COM3 etc.

<a id="macosでpicocomを使う"></a>

### Use picocom on macOS

For PCs using Homebrew:

```bash
brew install picocom
ls /dev/cu.usb*
```

GET IN `/dev/cu.usbserial-...` s `/dev/cu.usbmodem...` Specify.

```bash
UART_DEV=/dev/cu.usbserial-実際の番号
picocom --baud 115200 --databits 8 --parity n --stopbits 1 --flow n \
    --logfile "$PWD/jupiter2-uart-$(date +%Y%m%d-%H%M%S).log" "$UART_DEV"
```

If the device is not visible, check the macOS support and driver of the adapter. The end operation is the same as Linux.

<a id="4-起動ログとキー入力を確認する"></a>

## 4. Check the startup log and key input

1. Connect your PC’s serial terminal to start logging.
2. Normally boot Jupiter2. Do not press the FDL button.
3. Power on: 2 to lowercase `s` Press or repeat.
4. When you start with the U-Boot prompt, enter:

```text
version
printenv knl_name ramdisk_name dtb_dir
```

If the output is read and the response is returned to the input command, you can check both the transmission and reception.
It is recommended that you check the transmission path of PC → board side just by viewing the log.

SpacemiT[K3 Startup Guide](https://github.com/spacemit-com/docs-buildroot/blob/main/en/k3_buildroot/device/boot.md):
When starting `s` The key is to enter the U-Boot logo.
If the stop key or grace time differs depending on the board’s firmware version, check the UART display and its version settings.

**Please make sure that this U-Boot stop operation can be used before arriving and testing the new kernel.**
In the first connection confirmation `setenv`...`saveenv`・No flash operation required.
New kernel test after connection confirmation[Chapter 7 of Installation Procedures](milkv-jupiter2-stack-install.md#7-試験用boot-entryを追加する)Follow us
In RAM tests `saveenv` not to run.

<a id="5-接続できない場合"></a>

## 5. If you can not connect

| SYMPTOM | Check |
| --- | --- |
| serial device/COM is not available on PC | USB cable, adapter, driver. Can you connect only to DRD ports on Jupiter2? |
| Not open port | Access rights, occupancy by another software, and misrepresentation of specified device |
| Even if the body is launched, the character is not displayed | PCB TX→Adapter RX, GND, Power supply, UART terminal |
| Character | 115200/8N1, Signal voltage, GND, Wiring |
| Logs are visible but not keyed | Adapter TX→Board RX, no flow control, focus, send from startup |
| Go to Linux without stopping with s | The timing of operation and the stop key of the target U-Boot. Before changing the kernel setting, solve the problem. |

Disconnect the main unit and adapter USB when changing the wiring.
The F2 operation of the UEFI version, USB input mode by FDL, and U-Boot stop in UART are another operation.

<a id="6-参照資料と確認範囲"></a>

## 6. Reference Materials and Scope of Verification

- [Milk-V Jupiter2 Quick Start](https://milkv.io/docs/jupiter2/getting-started/quick-start):K3 Pico-ITX Guide
- [SpacemiT K3 Pico-ITX User Guide PDF](https://cdn-resource.spacemit.com/file/product/K3/k3_pico_ug_en.pdf):V1.4, 2026-11-06. Section 2.1, 3.2, 5.2.
- [K3 Pico-ITX Guide](https://docs.bit-brick.com/docs/k3_pico/pico_user_guide):Connection photos and Windows settings.
- [K3 Hardware Materials](https://docs.bit-brick.com/docs/k3_pico/pico_hw_resources): Check the circuit material corresponding to the board revision.
- [SpacemiT K3 Launch Guide](https://github.com/spacemit-com/docs-buildroot/blob/main/en/k3_buildroot/device/boot.md):U-Boot stop and start procedure.

Procedures based on the above connection diagram and materials. Operation confirmation that connected the actual machine and PC is not carried out.

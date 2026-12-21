# MakroKeyboard

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25489525.svg)](https://doi.org/10.5281/zenodo.25489525)
[![License: PolyForm Noncommercial 1.0.0](https://img.shields.io/badge/License-PolyForm%20Noncommercial%201.0.0-lightgrey.svg)](LICENSE)
[![Build](https://github.com/Mindstorms123/MakroKeyboard/actions/workflows/build.yml/badge.svg)](https://github.com/Mindstorms123/MakroKeyboard/actions/workflows/build.yml)

Firmware and PC software for a six-key macro pad. An ESP32-C3 reads the keys and sends a short command over USB; a small Python program on a Windows PC turns each command into a shortcut.

![The macro pad from above: a white 3D-printed frame with six black keycaps](docs/makrokeyboard.jpg)

## What the keys do

| GPIO | Command sent | Action on the PC |
| --- | --- | --- |
| 4 | `VOL_UP` | Volume up, repeats while held |
| 5 | `VOL_DOWN` | Volume down, repeats while held |
| 6 | `COPY` | Ctrl + C |
| 7 | `PASTE` | Ctrl + V |
| 8 | `WIN_SH_S` | Win + Shift + S (screenshot of an area) |
| 9 | `WIN_SH_N` | Ctrl + Shift + N (new folder in Explorer) |

To change a shortcut, edit the matching line in `macropad.py` (and `macropad.pyw`, which is the same script started without a console window).

## Parts

- ESP32-C3 mini board: [AliExpress](https://www.aliexpress.com/item/1005006149784075.html)
- 6 Cherry MX-style switches: [AliExpress](https://www.aliexpress.com/item/1005008431132461.html)
- Case: [6 Button ESP32 IoT Macro Pad](https://makerworld.com/de/models/696565-6-button-esp32-iot-macro-pad) on MakerWorld
- Keycaps: [Customizable Keycaps](https://makerworld.com/de/models/1385177-customizable-keycaps) on MakerWorld, with the symbols 🔊 🔉 📄 📋 📸 📁
- A USB-C cable and some wire

The case and the keycaps are designs by other makers on MakerWorld. This repository contains the firmware and the PC software.

## Wiring

No resistors are needed: the firmware uses the ESP32's internal pull-ups.

1. Connect one pin of every switch together and to **GND**.
2. Connect the other pin of each switch to one of **GPIO 4, 5, 6, 7, 8 and 9**, in the order you want (see the table above).

## Flash the firmware

1. Install the [Arduino IDE](https://www.arduino.cc/en/software/) and, in the Boards Manager, the **esp32** package by Espressif.
2. Open `Makropad_ESP32/Makropad_ESP32.ino`.
3. Connect the board by USB-C, select **Adafruit QT Py ESP32-C3** as the board and choose its port.
4. Click **Upload**.

The pad now prints one line per key press over USB serial at 115200 baud. Holding a volume key sends `VOL_UP_CONT` or `VOL_DOWN_CONT` about every 80 ms after the first 300 ms.

## PC software (Windows)

1. Install [Python](https://www.python.org/downloads/) and the libraries:

   ```
   pip install pyserial keyboard pystray pillow win10toast
   ```

2. Start the program:

   ```
   pythonw macropad.pyw
   ```

   It runs without a window and shows an icon in the system tray. It finds the pad on its own, shows a notification when it connects, and reconnects when the pad is unplugged and plugged in again. Use the tray icon's menu to check the status or quit.

3. Optional, start it with Windows:
   1. Open `macropad.vbs` and replace `C:\Your\Path\to\macropad.pyw` with the path on your PC.
   2. Press **Win + R**, type `shell:startup` and press Enter.
   3. Copy `macropad.vbs` into the folder that opens.

If the pad is not found, check its port in the Device Manager. The script looks for `COM5` and for the usual USB serial chips (CP210x, CH340); you can add your port in `find_esp32_port()`.

## Files

| File | Purpose |
| --- | --- |
| `Makropad_ESP32/Makropad_ESP32.ino` | Firmware for the ESP32-C3 |
| `macropad.pyw` / `macropad.py` | PC program, without and with a console window |
| `macropad.vbs` | Starts the program invisibly, for the autostart folder |
| `start_macropad.bat` | Alternative start script |

## License

The firmware and the scripts are © 2026 Leon Wüste, licensed under the [PolyForm Noncommercial License 1.0.0](LICENSE): you may use, change and share them for any noncommercial purpose, such as private use, study, research or charities. Commercial use is not allowed. This makes the project source-available, not open source in the OSI sense. Releases up to v1.0.1 were published under CC BY-NC 4.0.

The case and keycap designs keep their own licenses on MakerWorld.

## Citation

If you use this project in your work, please cite it via its DOI [10.5281/zenodo.25489525](https://doi.org/10.5281/zenodo.25489525) or the [CITATION.cff](CITATION.cff) file.

# SteelSeries Merc / Ideazon Zboard USB Compatibility Adapter

A standalone **Teensy 4.1 USB adapter** that allows the SteelSeries Merc gaming keyboard to work on modern Windows computers without relying on legacy SteelSeries drivers.

The Merc plugs into the Teensy's USB Host connection; the Teensy translates its keyboard and gaming-pad HID reports and presents standard USB keyboard and media controls to Windows. The adapter includes a 1.47-inch status LCD, a rotary encoder and a compact 3D-printed enclosure.


![Completed SteelSeries Merc USB adapter](images/Merc_adapter_finished.jpg)

*Completed SteelSeries Merc USB compatibility adapter, showing the assembled V7 enclosure with integrated LCD and rotary encoder.*

> **Project status:** The core adapter, display, encoder and enclosure have been built and tested. Two firmware variants have been prepared and tested on the Teensy 4.1: keyboard-only and full LCD/encoder. The Zboard button and three original profile buttons are not currently assigned new functions.

## Why This Project Exists

The SteelSeries Merc remains a capable gaming keyboard, particularly because of its dedicated gaming keypad. Unfortunately, maintaining its full functionality on modern versions of Windows has become increasingly difficult.

The original Ideazon Z Engine and SteelSeries software rely on legacy drivers that can encounter compatibility problems with modern Windows security requirements.

There are two significant challenges:

- **Windows driver security:** Modern Windows versions enforce kernel-mode driver signing requirements. Features such as Memory Integrity (Hypervisor-Protected Code Integrity, or HVCI) and the Microsoft Vulnerable Driver Blocklist can also prevent older or incompatible drivers from loading. These protections are important for system security, but can make maintaining legacy hardware difficult.

- **Game anti-cheat compatibility:** Some workarounds for legacy drivers involve enabling Windows Test Signing Mode or relaxing driver signature enforcement. These configurations can conflict with kernel-level anti-cheat systems, including Riot Vanguard and Easy Anti-Cheat, which may refuse to run when certain Windows security protections are disabled.

For a keyboard primarily used for gaming, having to choose between full keyboard functionality and compatibility with modern games is far from ideal.

**The goal of this project is to eliminate that dependency on legacy Windows drivers entirely.**

Rather than modifying Windows security settings, a dedicated Teensy 4.1 acts as a USB intermediary. It interprets the Merc's original keyboard and gaming-pad inputs and presents them to Windows using standard USB HID interfaces.

This approach allows the Merc to retain its distinctive gaming functionality without requiring Z Engine, legacy kernel drivers or Windows Test Signing Mode.

The project also explores whether this functionality can be provided in a compact, purpose-built device with a status display and a 3D-printed enclosure.

## Features

- Regular keyboard passthrough and translation of all **34 gaming-pad keys**.
- Simultaneous regular keyboard and gaming-pad input, including duplicate-output handling.
- Num Lock-dependent keypad behaviour, including standard numeric keypad HID usages when Num Lock is on.
- Original special keypad functions when Num Lock is off, including File Explorer on `*` and closing the active window with `/` (Alt + F4).
- Seven media controls: volume up/down, mute, previous track, play/pause, stop and next track.
- ErrorRollOver protection and release of held keys on Merc USB disconnection.
- Synchronisation of the Merc's Num Lock, Caps Lock and Scroll Lock LEDs with Windows.
- ST7789V3 LCD displaying Merc connection status.
- Rotary encoder rotation and push-button input, available for future interface functions.
- Optional Serial diagnostics during development.
- OpenSCAD enclosure source and ready-to-print STL files.

## How It Works

```text
SteelSeries Merc
      |
      | USB
      v
Teensy 4.1 USB Host  -->  HID translation firmware
      |
      | Teensy USB device (Micro-USB)
      v
Windows PC
```

The adapter is a hardware compatibility device, **not a Windows driver**. The keyboard is connected to the Teensy rather than directly to the PC.

## Required Electronics

| Quantity | Component | Specification |
|---:|---|---|
| 1 | Microcontroller | PJRC Teensy 4.1, without headers |
| 1 | LCD | DFRobot DFR0995, 1.47-inch, 172 × 320, ST7789V3 SPI |
| 1 | Rotary encoder | Core Electronics CE09436 |
| 1 | USB-A female breakout | Core Electronics CE09241 |
| 1 | Shielded USB Host cable | Approximately 75 mm |
| As required | Hookup wire | 30 AWG stranded |

The Teensy is powered by its USB connection to Windows. The LCD and encoder are powered from its **3.3V** rail. The Merc is connected to the dedicated USB Host interface through the USB-A breakout.

## Wiring

### LCD (DFRobot DFR0995)

| Display pin | Teensy 4.1 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SCLK | 13 |
| MOSI | 11 |
| CS | 10 |
| RES | 9 |
| DC | 8 |
| BLK | 7 (HIGH enables backlight) |

### Rotary Encoder (CE09436)

| Encoder pin | Teensy 4.1 |
|---|---|
| GND | GND |
| S1 | 2 |
| S2 | 3 |
| KEY | 4 |
| 5V (module label) | **3.3V**, not 5V |

**Important:** Teensy 4.1 GPIO pins are **not 5V tolerant**. The encoder module supports 3.3V operation. Check connections before applying power. The shielded USB Host cable must be wired to the Teensy's dedicated USB Host connections; do not confuse these with its Micro-USB device port.

## Firmware

The firmware is developed using Arduino IDE, **Teensyduino 1.62.0** and the **USBHost_t36** library.

Development USB Type: **Serial + Keyboard + Mouse + Joystick**.

The LCD integration uses:

- Adafruit ST7735 and ST7789 Library (ST7789 functionality)
- Adafruit GFX Library
- Adafruit BusIO

Two firmware variants are provided:

- **[Merc_Keyboard_Adapter v1.0](firmware/Merc_Keyboard_Adapter/Merc_Keyboard_Adapter.ino):** Keyboard translation, keypad mappings, media controls, LED synchronisation and USB recovery, without LCD or encoder dependencies.
- **[Merc_Adapter_LCD_Encoder v1.0](firmware/Merc_Adapter_LCD_Encoder/Merc_Adapter_LCD_Encoder.ino):** All keyboard-only functionality plus the LCD connection-status display and rotary encoder input detection.

See the [firmware installation and configuration guide](firmware/README.md) for requirements and upload instructions. Neither variant requires the original Z Engine software.

## 3D-Printed Enclosure

The V7 enclosure is a compact, sloped desktop case measuring approximately **85 × 75 mm**, with a front height of **20 mm** and rear height of **51 mm**.

It consists of five printed parts: Body, Top, Bottom, and left/right Teensy retaining tabs. The top is bonded to the body; the bottom remains removable using four pairs of neodymium magnets.

- [Ready-to-print STLs, tested PETG settings, hardware and assembly instructions](enclosure/stl/README.md)
- [Editable OpenSCAD source and export instructions](enclosure/source/README.md)

The enclosure uses M2, M2.5 and M3 heat-set inserts sized for the original build. Other fasteners can be accommodated by editing the OpenSCAD source. Refer to the enclosure documentation for exact dimensions and quantities.


### Hardware photographs

![Rear USB connections](images/Merc_adapter_rear.jpg)

*Rear view of the completed adapter, showing the USB-A connection for the Merc keyboard and Micro-USB connection to Windows.*

![Internal mounted electronics](images/Merc_adapter_internal_mounted.jpg)

*Internal assembly showing the Teensy 4.1, LCD, rotary encoder and USB-A breakout installed in their respective enclosure mounts.*

## Build Overview

1. Gather the electronics and enclosure hardware listed above and in the [STL assembly guide](enclosure/stl/README.md).
2. Wire the Merc USB-A breakout to the Teensy's dedicated USB Host connection.
3. For the full variant, wire the LCD and encoder according to the tables above. The keyboard-only variant does not need these components.
4. Select, compile and upload the appropriate firmware using the [firmware guide](firmware/README.md).
5. Test keyboard translation, keypad mappings and USB reconnection; for the full variant, also test the LCD and encoder.
6. Print the five enclosure components using the documented settings if building the full enclosure.
7. Install the heat-set inserts and mount the electronics, routing and insulating wiring and checking magnet polarity.
8. Confirm operation and clearances before bonding the top panel and attaching the magnetic bottom cover.

Do not connect or disconnect wiring while powered. Check polarity and ensure exposed connections cannot short against fasteners or other components.

## Testing and Known Limitations

The project has undergone hardware testing of:

- All 34 gaming-pad keys and regular keyboard passthrough.
- Multiple held gaming keys and duplicate regular/gaming key outputs.
- Merc disconnect and reconnect, including held-key release.
- Num Lock-dependent keypad behaviour and LED synchronisation.
- Seven dedicated media controls and media-key disconnect cleanup.
- Cold startup, hot-plug and Teensy USB reconnection.
- LCD connection-status display and encoder rotation/button input alongside keyboard translation.

Known limitations and deferred features:

- The original Merc's regular keyboard can report **ErrorRollOver** for certain key combinations. The adapter prevents invalid rollover usages from being forwarded, but cannot remove the keyboard's physical rollover limitation.
- The **Zboard button** is reserved for future functionality.
- The three original profile buttons have not yet been assigned functions in the adapter.
- Configurable profiles, macros and LCD/encoder menus are possible future enhancements, not required for basic operation.
- The Merc's two nonstandard indicator LEDs (**Enabled** and **Action**) are not currently controlled; the three standard lock LEDs work.

## Project Inspiration and Acknowledgements

This project was inspired by the work of **Andy Pielorz**, a fellow member of the SteelSeries Merc Facebook community.

Andy developed [merc-pi-proxy](https://github.com/pielorz/merc-pi-proxy), a Raspberry Pi-based solution for keeping the SteelSeries Merc keyboard functional on modern computers.

His project demonstrated that the Merc could be supported without relying on the original legacy drivers and inspired me to explore whether a smaller, more purpose-built alternative could be developed.

This led to the creation of a standalone USB compatibility adapter using a Teensy 4.1, with dedicated keyboard translation firmware, an integrated status display and a custom 3D-printed enclosure.

Many thanks to Andy for sharing his work with the Merc community and providing the inspiration for this project.

## AI-Assisted Development

This project was developed with assistance from **Microsoft Copilot** throughout the planning, Arduino firmware development, troubleshooting, documentation and OpenSCAD enclosure design.

AI was used to help develop and refine code, investigate hardware behaviour, interpret diagnostic results and iterate on the enclosure geometry.

All hardware assembly, physical testing, firmware validation and 3D-printing verification were performed by the project author. AI-generated suggestions and code were reviewed, tested and modified as necessary.

The project is shared openly so that other SteelSeries Merc owners can use, modify and improve it.

## Contributing

Issues, corrections and improvements are welcome once the repository is made public. Please share reproducible test results and relevant hardware details when reporting compatibility problems. Changes to enclosure geometry should include editable OpenSCAD source as well as updated STLs where applicable.

## License

Distributed under the **GNU General Public License v3.0 (GPL-3.0)**. See [LICENSE](LICENSE) for the full terms.

This is an independent community project and is not an official SteelSeries or Ideazon product.

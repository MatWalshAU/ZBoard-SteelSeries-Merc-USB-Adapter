# SteelSeries Merc / Ideazon Zboard USB Compatibility Adapter

A standalone **Teensy 4.1 USB adapter** that allows the SteelSeries Merc gaming keyboard to work on modern Windows computers without relying on legacy SteelSeries drivers.

The Merc connects to the Teensy's dedicated USB Host interface. The Teensy translates the Merc's keyboard and gaming-pad reports into standard USB keyboard and media controls for Windows. An optional LCD/encoder version adds a menu-driven interface and compile-time custom profiles.

![Completed SteelSeries Merc USB adapter](images/Merc_adapter_finished.jpg)

_Completed adapter with the V7 printed enclosure, LCD and rotary encoder._

**Project status:** The keyboard-only firmware v1.0 and LCD/encoder firmware v1.2 have been tested on a Teensy 4.1. The Zboard button and three original profile buttons are not assigned new functions.
### Keyboard Compatibility

**Important:** This project was developed and tested exclusively
using an original Ideazon Merc keyboard, manufactured before the
SteelSeries-branded version.

All USB HID analysis, device identification, key mappings and
functional testing were performed using this original keyboard.

The tested keyboard reports:

- Vendor ID (VID): `0x1038`
- Product ID (PID): `0x0210`

I have not tested the adapter with the later SteelSeries-branded
Merc keyboard and cannot currently confirm whether its USB
identifiers, HID reports or gaming-pad mappings are identical.

If differences exist, adapting the firmware should be relatively
straightforward, but compatibility with other revisions is not
currently guaranteed.

Feedback from owners of SteelSeries-branded Merc keyboards is
welcome, particularly USB device identifiers and any differences
in key behaviour.

## Why This Project Exists

The Merc's dedicated gaming keypad remains useful, but its original Z Engine and SteelSeries drivers can be difficult to maintain on modern Windows installations. Older drivers and workarounds that relax driver enforcement may conflict with Windows security protections or some games' anti-cheat requirements. Existing installations may still work.

This adapter avoids the need for those legacy Windows drivers by translating the Merc's HID inputs in a separate USB device, without requiring Windows Test Signing Mode or changes to kernel driver security.

## Features

- Regular keyboard passthrough and translation of **34 gaming-pad keys**.
- Simultaneous keyboard and gaming-pad input with duplicate-output handling.
- Num Lock-dependent keypad behaviour, including File Explorer on `*` and Alt+F4 on `/` when Num Lock is off.
- Seven standard media controls and synchronisation of Num, Caps and Scroll Lock LEDs.
- HID ErrorRollOver protection and held-key cleanup on Merc disconnect.
- Optional ST7789V3 LCD with **Status, Details and Profiles** tabs.
- Rotary encoder navigation, profile activation and 15-second return to Status.
- LCD/encoder firmware v1.2: protected Default profile, configurable named profiles, mapping inheritance, keyboard and modifier-combination overrides, validation diagnostics and red highlighting for invalid profiles.
- OpenSCAD enclosure source and ready-to-print STL files.

**Profile mappings are configured in firmware before compilation.** The release's example custom profiles initially have no overrides, so they behave like Default until configured.

See [the profile configuration reference](firmware/PROFILE_FORMAT.md) for the complete 34-key HID reference, examples and validation rules.

## How It Works

```text
SteelSeries Merc keyboard
        | USB
        v
Teensy 4.1 USB Host -> HID translation firmware
        | Teensy USB device (Micro-USB)
        v
Windows PC
```

This is a hardware compatibility adapter, **not a Windows driver**.

## Required Electronics

| Qty | Component | Original build specification |
|---|---|---|
| 1 | Microcontroller | PJRC Teensy 4.1, without headers |
| 1 | USB-A female breakout | Core Electronics CE09241 |
| 1 | Shielded USB Host cable | Approximately 75 mm |
| As needed | Hookup wire | 30 AWG stranded |
| Optional | LCD | DFRobot DFR0995, 1.47-inch, 172 x 320, ST7789V3 SPI |
| Optional | Rotary encoder | Core Electronics CE09436 |

The Teensy is powered through its Micro-USB connection to Windows. The Merc uses the dedicated USB Host connection; the LCD and encoder use **3.3V**.

### LCD wiring (DFRobot DFR0995)

| LCD | Teensy 4.1 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SCLK | 13 |
| MOSI | 11 |
| CS | 10 |
| RES | 9 |
| DC | 8 |
| BLK | 7 (HIGH enables backlight) |

### Encoder wiring (Core Electronics CE09436)

| Encoder | Teensy 4.1 |
|---|---|
| GND | GND |
| S1 | 2 |
| S2 | 3 |
| KEY | 4 |
| 5V-labelled supply | **3.3V, not 5V** |

**Important:** Teensy 4.1 GPIO is not 5V tolerant. Confirm the USB Host cable connections before applying power; the dedicated Host interface is different from the Micro-USB device port.

## Firmware

Built using Arduino IDE, Teensyduino **1.62.0**, `USBHost_t36`, and USB Type **Serial + Keyboard + Mouse + Joystick**.

- [Merc_Keyboard_Adapter v1.0](firmware/Merc_Keyboard_Adapter/Merc_Keyboard_Adapter.ino): Keyboard translation without LCD or encoder dependencies.
- [Merc_Adapter_LCD_Encoder v1.2](firmware/Merc_Adapter_LCD_Encoder/Merc_Adapter_LCD_Encoder.ino): Keyboard translation, LCD menu, encoder and selectable custom profiles.

The LCD firmware additionally uses Adafruit ST7735 and ST7789, Adafruit GFX and Adafruit BusIO libraries.

See the [firmware guide](firmware/README.md) for installation, wiring, menu operation and known limitations. See [PROFILE_FORMAT.md](firmware/PROFILE_FORMAT.md) for custom mapping instructions.

### LCD menu photographs

The v1.2 LCD provides a Status view, a scrollable profile list and clear validation warnings.

| Status | Profile selection | Invalid profile |
|---|---|---|
| <a href="images/lcd_status_defaults.jpg"><img src="images/lcd_status_defaults.jpg" alt="Status screen with Default active" width="220"></a> | <a href="images/lcd_profiles_scrolled.jpg"><img src="images/lcd_profiles_scrolled.jpg" alt="Profile list with FPS Gaming selected" width="220"></a> | <a href="images/lcd_profile_invalid.jpg"><img src="images/lcd_profile_invalid.jpg" alt="FPS Gaming invalid profile shown in red" width="220"></a> |

Yellow indicates the current selection, green and an asterisk identify the active profile, and red identifies a profile that cannot be activated. See the [LCD menu walkthrough](firmware/Merc_Adapter_LCD_Encoder/README.md) for all nine screenshots.

## 3D-Printed Enclosure

The tested V7 sloped enclosure is approximately **85 x 75 mm**, with a **20 mm** front height and **51 mm** rear height. It has five printed parts: Body, Top, Bottom, and two Teensy retaining tabs. The top is bonded to the body; the bottom is held with four pairs of neodymium magnets.

- [Ready-to-print STLs, PETG settings and assembly guide](enclosure/stl/README.md)
- [Editable OpenSCAD source and export instructions](enclosure/source/README.md)

The design uses M2, M2.5 and M3 heat-set inserts. See the enclosure guides for exact dimensions and quantities.

![Rear USB connections](images/Merc_adapter_rear.jpg)

_Rear view with the USB-A Merc connection and Micro-USB PC connection._

![Internal mounted electronics](images/Merc_adapter_internal_mounted.jpg)

_Internal assembly with Teensy, display, encoder and USB-A breakout._

## Build Overview

1. Gather the electronics and enclosure hardware.
2. Wire the Merc USB-A connector to the Teensy's dedicated USB Host interface.
3. For the LCD variant, wire the display and encoder as shown above.
4. Compile and upload the chosen firmware using the [firmware guide](firmware/README.md).
5. Test normal keys, gaming keys, keypad behaviour and USB reconnection; for v1.2 also test the LCD menus and profile activation.
6. Print and assemble the enclosure following the [STL assembly guide](enclosure/stl/README.md). Check clearances and magnet polarity before bonding.

Do not connect or rewire components while powered.

### Step-by-Step Build Guides

Beginner-friendly illustrated instructions are now available
for building the Merc USB Adapter.

The guides cover purchasing components, electronics assembly,
3D printing the enclosure, and installing the firmware.

**[View the Build Guides](docs/README.md)**

These instructions are available for community review.
Feedback and suggestions are welcome, particularly from
anyone attempting their first build.

## Testing and Known Limitations

Hardware tests have covered the 34 gaming-pad keys, regular keyboard passthrough, duplicate keys, modifier handling, lock LEDs, seven media controls, USB reconnect and held-key cleanup. The LCD/encoder variant has additionally been tested for menu navigation, profile inheritance, remapping across both HID collections, modifier combinations, invalid-profile rejection and scrolling.

- The Merc can report physical **ErrorRollOver** for some regular keyboard combinations. Firmware cannot remove that hardware limitation.
- The adapter sends a standard six-key keyboard report, not NKRO.
- The Zboard button and three original profile buttons have no new assigned actions.
- The nonstandard **Enabled** and **Action** indicators are not controlled.
- Profiles are compile-time configurations. Runtime profile editing, macros and a graphical profile editor are not included.
- Simultaneous independent media actions are not fully supported; the special `*` action shares Consumer Control output with media keys.

## Project Inspiration and Acknowledgements

This project was inspired by **Andy Pielorz**, a fellow member of the SteelSeries Merc Facebook community. Andy developed [merc-pi-proxy](https://github.com/pielorz/merc-pi-proxy), a Raspberry Pi solution that demonstrated how to support the Merc without the original legacy drivers. His work inspired this smaller, purpose-built Teensy adapter. Many thanks to Andy for sharing his work with the community.

## AI-Assisted Development

This project was developed with assistance from **Microsoft Copilot** in planning, Arduino firmware development, troubleshooting, documentation and OpenSCAD enclosure design. AI suggestions and code were reviewed and modified as necessary. Hardware assembly, physical testing, firmware validation and 3D-printing verification were performed by the project author.

## Contributing

Issues, corrections, tested mappings and improvements are welcome. Include the firmware variant, Teensyduino version, Merc VID/PID and reproduction steps. Enclosure changes should include editable OpenSCAD source as well as updated STLs.

## License

Distributed under the [GNU GPL v3.0](LICENSE). This is an independent community project, not an official SteelSeries or Ideazon product.

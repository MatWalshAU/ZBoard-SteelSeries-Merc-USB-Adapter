# Merc Adapter with LCD and Rotary Encoder (v1.2)

This is the **Teensy 4.1 LCD/encoder firmware** for the SteelSeries Merc USB compatibility adapter. It includes the verified keyboard translation features and adds menu-driven profile selection.

## Features

- Regular keyboard passthrough, all 34 gaming-pad mappings, Num Lock keypad behaviour and media controls.
- Status and Details LCD tabs, plus a scrollable Profiles list.
- Rotary encoder navigation and a 15-second inactivity return to Status.
- Protected Default profile and compile-time custom profile definitions.
- Key remapping across Keyboard and Consumer Control HID collections, including modifier combinations.
- Startup Serial validation diagnostics and red highlighting for invalid profiles.

The supplied custom profiles **FPS Gaming**, **MMORPG**, **Strategy** and **Racing** have no overrides by default. They inherit Default behaviour until you edit `Profiles.h` and recompile.

## Build

Keep `Merc_Adapter_LCD_Encoder.ino` and all supplied `.h` and `.cpp` files together in this sketch folder. Open the `.ino` in Arduino IDE, select **Teensy 4.1**, **600 MHz** and **Serial + Keyboard + Mouse + Joystick**, then compile and upload.

This variant requires the DFRobot DFR0995 ST7789V3 LCD and Core Electronics CE09436 encoder, plus the Adafruit ST7735/ST7789, Adafruit GFX and Adafruit BusIO libraries.

See the [firmware README](../README.md) for wiring, installation, operation, tests and limitations.

## Configure Profiles

Edit `Profiles.h` to define custom names and overrides. Default is protected, and unspecified keys inherit its mappings. Invalid profiles cannot be activated.

See the [profile format and HID mapping guide](../PROFILE_FORMAT.md) for syntax, all 34 source inputs, modifier masks and validation rules.

## License

See the repository [GPL-3.0 license](../../LICENSE).

# SteelSeries Merc USB Adapter: Firmware

This directory contains two firmware variants for the **Teensy 4.1 SteelSeries Merc USB Compatibility Adapter**. Both translate the Merc's legacy HID inputs into standard Windows keyboard and media controls without requiring the original Z Engine drivers.

## Choose a Version

| Feature | `Merc_Keyboard_Adapter` v1.0 | `Merc_Adapter_LCD_Encoder` v1.1 |
|---|:---:|:---:|
| Regular keyboard passthrough | Yes | Yes |
| All 34 gaming-pad mappings | Yes | Yes |
| Num Lock-dependent keypad | Yes | Yes |
| Seven standard media buttons | Yes | Yes |
| Num/Caps/Scroll LED synchronisation | Yes | Yes |
| USB disconnect recovery | Yes | Yes |
| Optional USB Serial diagnostics | Yes | Yes |
| ST7789V3 LCD connection status | No | Yes |
| Rotary encoder rotation and button detection | No | Yes |

**Choose the keyboard-only variant** if you want a simple adapter with no LCD or encoder. **Choose the full variant** if you have the additional display and encoder hardware. The encoder currently provides input detection and diagnostics, not profile or menu control.

## Hardware

### Both Variants

- PJRC **Teensy 4.1**, without headers in the original build.
- SteelSeries Merc keyboard.
- Core Electronics **CE09241** USB-A female breakout or an equivalent USB Host connector.
- Short shielded USB Host cable, approximately **75 mm** in the original build.
- Micro-USB cable connecting the Teensy to the Windows PC.

Connect the Merc to the Teensy's **dedicated USB Host interface**, not the Teensy's Micro-USB device port. The Teensy is powered by the Windows USB connection and supplies USB power to the Merc.

### Full Variant Only

- DFRobot **DFR0995** 1.47-inch **172 × 320 ST7789V3 SPI LCD**.
- Core Electronics **CE09436** rotary encoder with push button.

LCD connections:

| LCD | Teensy 4.1 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SCLK | 13 |
| MOSI | 11 |
| CS | 10 |
| RES | 9 |
| DC | 8 |
| BLK | 7, HIGH = on |

Encoder connections:

| Encoder | Teensy 4.1 |
|---|---|
| GND | GND |
| S1 | 2 |
| S2 | 3 |
| KEY | 4 |
| 5V-labelled supply pin | **3.3V** |

The encoder module supports 3.3V operation. **Do not apply 5V to Teensy GPIO pins.** Both peripherals share the Teensy's 3.3V and GND rails.

## Development Environment

The original firmware was developed and hardware-tested with:

- **Arduino IDE**
- **Teensyduino 1.62.0**
- **Board:** Teensy 4.1
- **CPU speed:** 600 MHz
- **USB Type:** `Serial + Keyboard + Mouse + Joystick`
- **USB Host library:** `USBHost_t36` (supplied with Teensy support)

The specified USB Type is important: the firmware uses keyboard HID, Consumer Control media output and USB Serial diagnostics. Mouse and joystick interfaces are present in this USB configuration but are not used by the current application.

### Additional Libraries for the Full Variant

Install these using Arduino IDE Library Manager, accepting dependencies when prompted:

- **Adafruit ST7735 and ST7789 Library** (uses its ST7789 support)
- **Adafruit GFX Library**
- **Adafruit BusIO**

The **keyboard-only variant does not require these Adafruit display libraries**.

## Compile and Upload

1. Install Arduino IDE and Teensy support.
2. Download the variant you want. Keep the `.ino` inside an Arduino sketch folder with the **same base name**:
   - `Merc_Keyboard_Adapter/Merc_Keyboard_Adapter.ino`, or
   - `Merc_Adapter_LCD_Encoder/Merc_Adapter_LCD_Encoder.ino`.
3. Open the sketch in Arduino IDE.
4. Select **Tools → Board → Teensy 4.1**.
5. Select **Tools → USB Type → Serial + Keyboard + Mouse + Joystick** and **CPU Speed → 600 MHz**.
6. Compile and upload the sketch to the Teensy.
7. Connect the Merc to the USB Host breakout and verify regular keys, gaming-pad keys and Num Lock operation.
8. For the full variant, verify the LCD connection indicator and encoder inputs.

Do not connect or rewire components while powered. Confirm USB Host power, data and ground connections before attaching the keyboard.

## What the Firmware Does

The Merc identifies as **VID `0x1038`, PID `0x0210`** and exposes separate Keyboard and Consumer Control HID collections. Some gaming-pad keys are reported through Consumer Control rather than the standard keyboard interface.

A custom `USBHIDInput` handler processes both collections. It:

- Tracks physical keyboard and gaming-pad state.
- Translates the unusual gaming-pad usages to standard keyboard usages.
- Combines modifiers and deduplicates identical output keys.
- Sends standard six-key keyboard reports.
- Preserves the selected output for a held key when Num Lock changes.
- Handles HID ErrorRollOver without forwarding invalid usages.
- Clears held keyboard and media states when the Merc disconnects.
- Forwards Windows Num/Caps/Scroll Lock state to the Merc's three standard indicator LEDs.

### Special Keypad Behaviour

| Key | Num Lock OFF | Num Lock ON |
|---|---|---|
| Physical `/` | Alt + F4 (close active window) | Keypad `/` |
| Physical `*` | Open File Explorer | Keypad Multiply |
| Other mapped keypad keys | Original Merc function | Standard numeric keypad usage |

**Caution:** With Num Lock off, pressing the Merc's `/` key can close the active application. Save work before testing.

### Media and Other Buttons

The seven standard media controls are supported: volume up, volume down, mute, previous track, play/pause, stop and next track.

The Zboard button is reserved for future use. The original three profile buttons do not currently provide profile switching.

## Debugging

Both variants include:

```cpp
constexpr bool DEBUG_KEYS = false;
```

Set this to `true` and recompile to enable detailed input/output diagnostics in Arduino Serial Monitor. The full variant also reports encoder rotation and button events in debug mode.

With debugging disabled, routine key-event logging is suppressed. Connection messages and ErrorRollOver warnings remain available. USB Serial is part of the required USB Type configuration.

## Known Limitations

- Some regular keyboard key combinations trigger the Merc's **physical ErrorRollOver limitation**. Firmware protects against forwarding the invalid usage but cannot increase the Merc's native key matrix rollover.
- The keyboard output uses a standard **six-key report**, not NKRO.
- Simultaneous independent media-button outputs are not fully supported. Normal single-button media operation and disconnect cleanup have been tested.
- The special keypad `*` function and standard media keys share a Consumer Control output; overlapping use is not a supported scenario.
- The Merc's **Enabled** and **Action** indicators are not currently controlled. Num Lock, Caps Lock and Scroll Lock LEDs are supported.
- The full variant's encoder is currently diagnostic-only; configurable profiles, macros and display menus are deferred.

## Verification

Both variants were compiled and uploaded on the actual Teensy 4.1 hardware. Targeted tests included gaming W, Num Lock keypad switching, media controls, USB disconnect/reconnect and physical LED operation. The full variant was also tested with the LCD and encoder connected.

This is a record of the tests performed, not a guarantee of compatibility with every keyboard revision, Windows installation or game.

## Contributing

Bug reports, tested mappings and improvements are welcome. Please identify the firmware variant, Teensyduino version, Merc VID/PID, and steps to reproduce any issue. Preserve correct press/release and disconnect behaviour when changing HID mappings.

The project used Microsoft Copilot for AI-assisted development. See the [main project README](../README.md) for the full disclosure and project acknowledgements.

## License

Distributed under **GNU GPL v3.0**. See the repository [LICENSE](../LICENSE) file.

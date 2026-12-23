# SteelSeries Merc USB Adapter: Firmware

Two Teensy 4.1 firmware variants translate the Merc's legacy HID input into standard Windows keyboard and media controls without the original Z Engine drivers.

## Choose a Version

| Feature | Merc_Keyboard_Adapter v1.0 | Merc_Adapter_LCD_Encoder v1.2 |
|---|---|---|
| Regular keyboard passthrough and all 34 gaming-pad mappings | Yes | Yes |
| Num Lock-dependent keypad and seven media controls | Yes | Yes |
| Num/Caps/Scroll LED synchronisation | Yes | Yes |
| USB disconnect recovery and Serial diagnostics | Yes | Yes |
| ST7789V3 LCD status and details | No | Yes |
| Encoder-controlled menus and profile activation | No | Yes |
| Compile-time custom profiles and modifier combinations | No | Yes |
| Profile validation and LCD invalid-profile highlighting | No | Yes |

Choose the keyboard-only variant for a simple adapter. Choose the LCD/encoder variant if you have the additional display and encoder hardware and want menu-controlled profiles.

## Hardware

Both variants use a **PJRC Teensy 4.1**, SteelSeries Merc keyboard, USB Host breakout (Core Electronics CE09241 or equivalent), a short shielded Host cable (approximately 75 mm in the original build) and a Micro-USB connection to the Windows PC.

The Merc connects to the Teensy's **dedicated USB Host interface**, not the Micro-USB device port. The Teensy is powered from the PC and supplies power to the Merc.

### LCD/encoder variant

- **LCD:** DFRobot DFR0995, 1.47-inch, 172 x 320, ST7789V3 SPI.
- **Encoder:** Core Electronics CE09436 with push button.

| LCD pin | Teensy 4.1 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SCLK | 13 |
| MOSI | 11 |
| CS | 10 |
| RES | 9 |
| DC | 8 |
| BLK | 7, HIGH = on |

| Encoder pin | Teensy 4.1 |
|---|---|
| GND | GND |
| S1 | 2 |
| S2 | 3 |
| KEY | 4 |
| 5V-labelled supply pin | **3.3V** |

**Do not apply 5V to Teensy GPIO.** Disconnect power before rewiring.

## Development Environment

The original firmware was developed and hardware-tested using:

- Arduino IDE with Teensyduino **1.62.0**
- **Board:** Teensy 4.1
- **CPU speed:** 600 MHz
- **USB Type:** Serial + Keyboard + Mouse + Joystick
- **USB Host library:** `USBHost_t36` (included with Teensy support)

The LCD variant also requires the **Adafruit ST7735 and ST7789**, **Adafruit GFX**, and **Adafruit BusIO** libraries, available through Arduino Library Manager. The keyboard-only variant does not require these display libraries.

## Compile and Upload

1. Install Arduino IDE and Teensy support.
2. Keep the `.ino` and all accompanying `.h`/`.cpp` files in the variant's sketch folder. The `.ino` basename must match its folder name:
   - `Merc_Keyboard_Adapter/Merc_Keyboard_Adapter.ino`
   - `Merc_Adapter_LCD_Encoder/Merc_Adapter_LCD_Encoder.ino`
3. Open the sketch in Arduino IDE.
4. Select **Teensy 4.1**, **600 MHz**, and **Serial + Keyboard + Mouse + Joystick**.
5. Compile and upload.
6. Test regular keys, gaming keys, Num Lock behaviour and USB reconnect. For the LCD variant, also test the menu, encoder and profiles.

Do not connect or rewire components while powered. Verify Host power, data and ground connections before attaching the Merc.

## What the Firmware Does

The Merc identifies as **VID 0x1038, PID 0x0210** and reports inputs through both Keyboard and Consumer Control HID collections. A custom `USBHIDInput` handler processes both, translates the gaming-pad usages, tracks press/release state, handles duplicate outputs and modifiers, and sends standard six-key keyboard reports. It protects against forwarding HID ErrorRollOver and clears held states on disconnect. Windows Num/Caps/Scroll state is forwarded to the Merc's standard lock LEDs.

### Special Keypad Behaviour

| Physical key | Num Lock OFF | Num Lock ON |
|---|---|---|
| `/` | Alt+F4 (close active window) | Keypad `/` |
| `*` | Open File Explorer | Keypad Multiply |
| Other mapped keypad keys | Original Merc function | Standard numeric keypad usage |

**Caution:** With Num Lock off, `/` can close the active application. Save work before testing.

### Media and Other Buttons

Seven media controls are supported: volume up, volume down, mute, previous track, play/pause, stop and next track. The Zboard button and three original profile buttons do not currently control profiles.

## LCD and Encoder Menus (v1.2)

The LCD/encoder variant has three tabs:

- **Status:** Merc connection, lock indicators and active profile.
- **Details:** Adapter and firmware information.
- **Profiles:** Scrollable list of Default and user-defined profiles, with a distinct Back entry and a scrollbar.

Rotate the encoder to navigate; press it to enter a menu, select a profile and choose **Activate** or **Back**. The active profile is indicated in the list and shown on Status. After approximately **15 seconds** without interaction, the LCD returns to Status.

Invalid profiles are shown with a **red background** and cannot be activated. Serial validation diagnostics identify the error at startup.

### LCD menu examples

| Status | Details | Profile list |
|---|---|---|
| <a href="../images/lcd_status_defaults.jpg"><img src="../images/lcd_status_defaults.jpg" alt="Status showing Default active" width="220"></a> | <a href="../images/lcd_details.jpg"><img src="../images/lcd_details.jpg" alt="Details showing Teensy 4.1 and firmware v1.2" width="220"></a> | <a href="../images/lcd_profiles_defaults.jpg"><img src="../images/lcd_profiles_defaults.jpg" alt="Profile list with Default active" width="220"></a> |

| Scrolled selection | Activate | Invalid profile |
|---|---|---|
| <a href="../images/lcd_profiles_scrolled.jpg"><img src="../images/lcd_profiles_scrolled.jpg" alt="FPS Gaming selected in profile list" width="220"></a> | <a href="../images/lcd_profile_activate.jpg"><img src="../images/lcd_profile_activate.jpg" alt="FPS Gaming Activate option selected" width="220"></a> | <a href="../images/lcd_profile_invalid.jpg"><img src="../images/lcd_profile_invalid.jpg" alt="Invalid FPS Gaming highlighted red" width="220"></a> |

Yellow highlights the selected item; the green asterisk marks the **active** profile, which may differ from the selected item. Red marks an invalid profile. For the complete nine-image walkthrough, see the [LCD/encoder firmware README](Merc_Adapter_LCD_Encoder/README.md).

## Custom Profiles (v1.2)

The protected **Default** profile retains the original Merc mappings. Custom profiles are defined in `Merc_Adapter_LCD_Encoder/Profiles.h` and inherit Default mappings unless an explicit override is configured. The release example profiles are **FPS Gaming**, **MMORPG**, **Strategy** and **Racing**, all with no overrides by default.

Custom overrides can target the **34 gaming-pad inputs** across both HID collections, including keyboard keys with Ctrl, Shift, Alt or GUI modifier combinations. The current profile system does not edit mappings at runtime. Change `Profiles.h`, compile and upload to apply edits.

Validation rejects duplicate or unknown sources, invalid output usages, unsupported configurations, invalid names and inconsistent mapping tables. Profile names are limited to **14 characters**. A profile with no overrides uses `nullptr, 0` and is valid.

For the complete mapping reference, profile examples and validation rules, see **[PROFILE_FORMAT.md](PROFILE_FORMAT.md)**.

## Debugging

`DEBUG_KEYS` can be enabled in the sketch for detailed input/output logging in Arduino Serial Monitor. The LCD variant also prints profile validation results at startup even when key-event debugging is disabled. Connection and ErrorRollOver warnings may still be printed with routine debugging disabled.

## Known Limitations

- **Keyboard revision compatibility:** Firmware development and
  testing were performed exclusively with an original Ideazon Merc
  keyboard (VID `0x1038`, PID `0x0210`). Compatibility with later
  SteelSeries-branded Merc keyboards has not been verified.
  Different USB identifiers or HID mappings may require firmware
  changes.
- The Merc's physical keyboard matrix can generate ErrorRollOver for some key combinations; firmware cannot remove this limitation.
- Output uses a standard six-key report, not NKRO.
- Independent simultaneous media outputs are not fully supported; the special `*` function shares Consumer Control output with media keys.
- The Merc's nonstandard **Enabled** and **Action** indicators are not controlled.
- The Zboard button and original three profile buttons have no new assignments.
- Profiles are configured at compile time. Macros, runtime editing and a graphical editor are not included.
- The keyboard-only variant does not support the LCD menu or custom profile system.

## Verification

Both variants were compiled and uploaded to physical Teensy 4.1 hardware. The LCD/encoder firmware was additionally tested for menu navigation, scrolling, active-profile selection, invalid-profile rejection, profile inheritance, remapping across Keyboard and Consumer Control collections, modifier combinations and held-key behaviour during profile switching.

These are reported tests, not a guarantee of compatibility with every Merc revision, Windows installation or game.

## Contributing

Bug reports and tested mappings are welcome. Include firmware variant, Teensyduino version, Merc VID/PID and reproduction steps. Preserve correct press/release and disconnect behaviour when changing HID mappings. Microsoft Copilot assisted development; see the [main README](../README.md) for acknowledgements and disclosure.

## License

Distributed under [GNU GPL v3.0](../LICENSE).

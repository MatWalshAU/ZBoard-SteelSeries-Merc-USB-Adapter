# Merc USB Adapter: Compile-time Profile Format

**Version:** Firmware v1.2  
**Applies to:** `Merc_Adapter_LCD_Encoder` (LCD/encoder variant only)  
**Purpose:** Configuration reference for `Profiles.h` and a future profile generator.

> **Compatibility:** This guide describes the v1.2 LCD/encoder firmware. The keyboard-only v1.0 variant does not include the profile manager or LCD menus.

### Keyboard Revision Compatibility

The 34 gaming-pad HID mappings documented here were obtained
from an original Ideazon Merc keyboard.

The mappings have not been independently verified against the
later SteelSeries-branded Merc.

Other keyboard revisions may report different HID usages or
USB identifiers. The mapping reference should therefore be
treated as specific to the tested original Ideazon Merc until
additional revisions have been verified.

## Overview

Profiles are compiled into the Teensy 4.1 firmware. They are **not** loaded from an SD card or changed by an external application at runtime. The LCD lets you activate a profile already compiled into the firmware.

- Profile index **0** is the protected **Default**. Its original mapping data lives in `DefaultProfile.h`; do not define it again in `Profiles.h`.
- Custom profiles are listed in `Profiles.h`. Each can override selected gaming-pad inputs and inherits Default for everything else.
- `ProfileManager.h/.cpp` validates and selects profiles; `DisplayMenu.h/.cpp` presents them.
- The main `.ino` handles HID input, output, key press/release tracking, keypad behaviour, media and connection recovery.
- The original keypad star/Explorer behaviour and Num Lock-dependent slash behaviour remain core firmware functions, not general-purpose profile overrides in v1.2.

## Data structures

`ProfileManager.h` defines these fields:

```cpp
struct ProfileOverride {
  uint16_t usagePage;
  uint16_t inputUsage;
  uint8_t outputUsage;
  uint8_t outputModifier;
};

struct ProfileDefinition {
  const char *name;
  const ProfileOverride *overrides;
  size_t overrideCount;
};
```

A mapping row has the form:

```cpp
{sourceUsagePage, sourceUsage, destinationKeyboardUsage, modifierMask}
```

- **`usagePage`** identifies the *input* HID collection: `0x07` for Keyboard, `0x0C` for Consumer Control.
- **`inputUsage`** is the original Merc gaming-pad usage from the source reference below. Do not substitute the character printed on the key.
- **`outputUsage`** is a USB HID **Keyboard** usage, not an ASCII value or an Arduino `KEY_*` constant. Set it to `0` for a modifier-only output.
- **`outputModifier`** is an eight-bit HID modifier mask; `0x00` means no modifier. Combine bits with bitwise OR or their hexadecimal sum.

The Consumer Control source page is used for nine gaming-pad inputs, but the remapped destination is still a standard keyboard usage. Consumer media actions are not currently supported as arbitrary profile destinations.

## Release configuration (`Profiles.h`)

The v1.2 release includes four named example profiles, **without any custom overrides**. Each inherits all original Default mappings. This makes the firmware safe to try without unexpectedly changing gaming keys.

```cpp
#pragma once
#include "ProfileManager.h"

static const ProfileDefinition customProfiles[] = {
  {"FPS Gaming", nullptr, 0},
  {"MMORPG",    nullptr, 0},
  {"Strategy",  nullptr, 0},
  {"Racing",    nullptr, 0}
};

static constexpr size_t CUSTOM_PROFILE_COUNT =
    sizeof(customProfiles) / sizeof(customProfiles[0]);
```

## Example: add custom overrides

To change **Gaming W** to **Up Arrow** and **Gaming T** to **Ctrl+Shift+S** in FPS Gaming, add this table above `customProfiles`:

```cpp
static const ProfileOverride fpsOverrides[] = {
  {0x0C, 0x0223, 0x52, 0x00}, // Gaming W -> Up Arrow
  {0x07, 0x006B, 0x16, 0x03}  // Gaming T -> Ctrl+Shift+S
};
```

Then replace only the FPS Gaming entry in `customProfiles` with:

```cpp
{"FPS Gaming", fpsOverrides,
 sizeof(fpsOverrides) / sizeof(fpsOverrides[0])},
```

These mappings were hardware-tested during development but are **examples, not enabled in the release configuration**. Keep all other profile entries and the `CUSTOM_PROFILE_COUNT` calculation unchanged.

A profile with `nullptr, 0` is valid and inherits every Default mapping. Add or remove custom profile entries as needed, then recompile and upload. The LCD list includes a final **Back** row automatically and scrolls when necessary.

**Variable does not mean unlimited:** Profile count is derived from the array rather than fixed at two, but flash/RAM capacity, validation time, readable LCD navigation and the compiled firmware remain practical limits. Each custom profile currently permits at most **34 overrides**. There is no tested maximum total number of profiles; increase counts gradually and test on the actual hardware.

## All 34 supported gaming-pad sources

The source page and input usage must match **both** columns. The outputs below are the original Default outputs, provided as a reference. `MOD_LSHIFT`, `MOD_LCTRL`, and `MOD_LALT` correspond to `0x02`, `0x01`, and `0x04` respectively.

| Merc key identifier | Input page | Input usage | Default output | Default modifier |
|---|---|---|---|---|
| `G_1` | `0x07` | `0x59` | `0x1E` | `0` |
| `G_2` | `0x07` | `0x5A` | `0x1F` | `0` |
| `G_3` | `0x07` | `0x5B` | `0x20` | `0` |
| `G_4` | `0x07` | `0x5C` | `0x21` | `0` |
| `G_5` | `0x07` | `0x5D` | `0x22` | `0` |
| `G_6` | `0x07` | `0x5E` | `0x23` | `0` |
| `G_7` | `0x07` | `0x5F` | `0x24` | `0` |
| `G_8` | `0x07` | `0x60` | `0x25` | `0` |
| `G_9` | `0x07` | `0x61` | `0x26` | `0` |
| `G_10` | `0x07` | `0x62` | `0x27` | `0` |
| `G_11` | `0x07` | `0x57` | `0x2D` | `0` |
| `G_Q_LOAD` | `0x07` | `0x76` | `0x76` | `0` |
| `G_PRT_SCR` | `0x07` | `0x46` | `0x46` | `0` |
| `G_Q_SAVE` | `0x07` | `0x79` | `0x79` | `0` |
| `G_CAPS` | `0x07` | `0x77` | `0x39` | `0` |
| `G_L_SHIFT` | `0x07` | `0x54` | `0` | `MOD_LSHIFT` |
| `G_L_CTRL` | `0x07` | `0x63` | `0` | `MOD_LCTRL` |
| `G_T` | `0x07` | `0x6B` | `0x17` | `0` |
| `G_F` | `0x07` | `0x67` | `0x09` | `0` |
| `G_G` | `0x07` | `0x6C` | `0x0A` | `0` |
| `G_V` | `0x07` | `0x6D` | `0x19` | `0` |
| `G_B` | `0x07` | `0x6E` | `0x05` | `0` |
| `G_P` | `0x07` | `0x74` | `0x13` | `0` |
| `G_C` | `0x07` | `0x6F` | `0x06` | `0` |
| `G_SPACE` | `0x07` | `0x55` | `0x2C` | `0` |
| `G_Q` | `0x0C` | `0x0227` | `0x14` | `0` |
| `G_W` | `0x0C` | `0x0223` | `0x1A` | `0` |
| `G_E` | `0x0C` | `0x0221` | `0x08` | `0` |
| `G_A` | `0x0C` | `0x0224` | `0x04` | `0` |
| `G_S` | `0x0C` | `0x0226` | `0x16` | `0` |
| `G_D` | `0x0C` | `0x0225` | `0x07` | `0` |
| `G_R` | `0x0C` | `0x022A` | `0x15` | `0` |
| `G_TAB` | `0x0C` | `0x0192` | `0x2B` | `0` |
| `G_L_ALT` | `0x0C` | `0x018A` | `0` | `MOD_LALT` |

**Not part of the 34 gaming-pad overrides:** `K_NUMPAD_STAR` uses Consumer Control input `0x0194` and has separate Num Lock-dependent handling. The numeric keypad and ordinary keyboard passthrough are also outside the current custom profile source list.

## Output keyboard usages

Common USB HID keyboard destinations:

| Key/action | Usage |
|---|---|
| A through Z | `0x04` through `0x1D` |
| 1 through 9, then 0 | `0x1E` through `0x27` |
| Enter | `0x28` |
| Escape | `0x29` |
| Backspace | `0x2A` |
| Tab | `0x2B` |
| Space | `0x2C` |
| F1 through F12 | `0x3A` through `0x45` |
| Print Screen | `0x46` |
| Right Arrow | `0x4F` |
| Left Arrow | `0x50` |
| Down Arrow | `0x51` |
| Up Arrow | `0x52` |

Current validator accepts destination keyboard usages from **`0x04` to `0xA4`**, or `0` when a nonzero modifier is specified. This is only a **numeric range check**. It does not prove every value in the range is a defined USB HID keyboard usage or that Windows and the Teensy keyboard output will handle it as intended. For example, reserved or unsupported usages may still pass validation. A future editor should use an explicit, tested destination allowlist rather than offering every number in that range.

## Modifier masks

| Modifier | Bit |
|---|---|
| Left Ctrl | `0x01` |
| Left Shift | `0x02` |
| Left Alt | `0x04` |
| Left GUI / Windows | `0x08` |
| Right Ctrl | `0x10` |
| Right Shift | `0x20` |
| Right Alt | `0x40` |
| Right GUI / Windows | `0x80` |

Examples: Ctrl+Shift = `0x03`; Ctrl+Alt = `0x05`; Ctrl+Shift+Alt = `0x07`. Both Shift+Y and Ctrl+Shift+S were hardware-tested, including modifier release. Not every possible combination has been hardware-tested.

## Validation and fallback

`ProfileManager::validate()` rejects:

1. Invalid profile index.
2. Missing/empty name or name longer than **14 characters**.
3. Missing mapping table when `overrideCount` is nonzero, or more than **34 overrides in one custom profile**.
4. Input usages not in the supported 34 gaming-pad source list.
5. Destination outside the supported keyboard range, or a row with both output and modifier set to zero.
6. Duplicate source pairs **within one profile** (same page and usage).

Valid output-plus-modifier combinations and modifier-only outputs are accepted. Validation occurs **at runtime**, not as a compile-time error. Invalid custom profiles cannot be activated; the previously active profile remains selected. The LCD marks invalid entries with a red background and startup Serial diagnostics report the validation result. Default remains available as a fallback.

**Limits and caveats:**

- Names longer than 14 characters are rejected by current validation, even if the LCD could render part of them. A long name may overflow on the LCD before activation is attempted.
- A source usage is identified by the pair `(usagePage, inputUsage)`; the two HID collections must not be merged by usage number alone.
- Remapping currently applies to the gaming pad only, not the entire keyboard.
- Mapping output is latched on keydown so a held key does not change output halfway through a profile switch. Test release behaviour whenever adding new mapping types.
- The active profile starts as Default on firmware restart; remembering the last selected profile is not part of this implementation.
- Custom mappings inherit original keypad, star, slash, media and LED functionality unless future firmware explicitly extends their configurability.
- The profile table is C++ compiled into firmware. It is not JSON, CSV, or a file parsed on the Teensy.
- Source validation checks the known 34 gaming-pad usages. It does not currently check every possible output key for semantic correctness, nor does it validate interactions between different overrides beyond duplicate sources.
- The keyboard-only firmware variant does not automatically gain profile support from this document. It would need the relevant profile manager integration.

## Editing and testing workflow

1. Preserve a known-good sketch copy.
2. Edit only `Profiles.h` to define names and override arrays.
3. Compile and upload with Arduino IDE / Teensyduino for Teensy 4.1.
4. Read the startup **PROFILE VALIDATION** summary in Serial Monitor.
5. Check the LCD Profiles list for red invalid entries.
6. Activate the custom profile and test remapped keys in a disposable application such as Notepad.
7. Switch back to Default and verify original outputs, held-key release and special-key behaviour.

## Contract for a future graphical editor

The editor should generate **only** the `Profiles.h` custom definitions, leaving `DefaultProfile.h`, `ProfileManager` and the `.ino` unchanged. Recommended editor-side checks:

- Pick inputs from the 34-key source catalog above, retaining HID usage page and usage.
- Pick output keys from a curated HID Keyboard usage list, plus modifier bits.
- Enforce unique `(usagePage, inputUsage)` per profile, 14-character names, and the firmware's supported output rules.
- Allow users to omit unchanged keys; those inherit Default.
- Export valid C++ arrays with computed `overrideCount` and `CUSTOM_PROFILE_COUNT`.
- Preview what each profile changes and warn that compiling/uploading is required.

**Compatibility note:** This documents the v1.2 profile interface, not a promise of an unchanged format in future firmware. A future graphical editor should identify the firmware version it targets and version its export format.

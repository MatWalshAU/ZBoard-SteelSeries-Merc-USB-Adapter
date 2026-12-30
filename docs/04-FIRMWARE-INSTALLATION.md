# 04. Firmware Installation

**Merc USB Adapter | Beginner Build Guide | Draft for review**

This guide explains how to install Arduino IDE on Windows, compile the Merc USB Adapter firmware and upload it to a Teensy 4.1. No previous Arduino experience is required.

> **Before starting:** Complete the wiring and inspection steps in [02. Electronics Assembly](02-ELECTRONICS-ASSEMBLY.md). The Teensy is programmed through its **Micro-USB port**, not the USB-A socket for the Merc. Never power a build with uncertain power or USB Host wiring.

## 1. What you need

- A Windows 10 or Windows 11 PC with internet access for the initial downloads.
- Teensy 4.1, assembled and checked.
- A **USB-A to Micro-USB data cable** (not a charging-only cable).
- Free [Arduino IDE 2](https://www.arduino.cc/en/software).
- Teensy board support, installed in Arduino IDE.
- The [Merc USB Adapter v1.2 source code](https://github.com/MatWalshAU/ZBoard-SteelSeries-Merc-USB-Adapter/releases/tag/v1.2).

You do **not** need the original Z Engine drivers.

## 2. Install Arduino IDE 2

1. Open the [official Arduino download page](https://www.arduino.cc/en/software).
2. Download **Arduino IDE 2** for Windows.
3. Run the installer and follow its prompts.
4. Launch Arduino IDE when installation finishes.

**Expected result:** Arduino IDE opens with an editor and toolbar.

![Arduino IDE 2 main window](../images/Merc_adapter_Arduino_IDE.jpg)

*Arduino IDE 2 main window after installation.(shows editor with project already open)*

## 3. Install Teensy board support

1. In Arduino IDE, open **File > Preferences**.
2. Find **Additional boards manager URLs**.
3. Add the following address exactly:

   ```text
   https://www.pjrc.com/teensy/package_teensy_index.json
   ```

4. Save your changes.

![Arduino IDE Preferences showing the Teensy Boards Manager URL](../images/Merc_adapter_Arduino_Preferences.jpg)

*Arduino IDE Preferences with the Teensy Boards Manager URL configured.*

5. Open **Boards Manager** using the board icon on the left.
6. Search for **Teensy**.
7. Install the **Teensy** package from PJRC. The tested build used **Teensyduino 1.62.0**.

![Arduino IDE Boards Manager showing Teensy installed](../images/Merc_adapter_Arduino_Teensy_Boards.jpg)

*Teensy board support installed through Arduino IDE Boards Manager.*

8. Wait for installation to finish.

**Expected result:** **Teensy 4.1** becomes available in the board selection menu. For Arduino IDE 2, the Teensy support is installed through Boards Manager, not through the older separate installer. See the [PJRC installation instructions](https://www.pjrc.com/teensy/td_download.html).

## 4. Install the LCD libraries (full version only)

The **keyboard-only firmware** does not need the LCD-specific Adafruit libraries. If you built the keyboard-only version, skip to Section 5.

For the **LCD and encoder firmware**, install the following libraries through Arduino IDE's **Library Manager**:

| Library name to search for | Version used in the tested build |
|---|---|
| **Adafruit GFX Library** | **2.0.1** |
| **Adafruit BusIO** | **1.17.4** |
| **Adafruit ST7735 and ST7789 Library** | **1.12.0** |

1. Open the **Library Manager** using the books icon on the left of Arduino IDE.
2. Search for **Adafruit GFX Library**.
3. Select version **2.0.1** if available and click **Install**.
4. Repeat for **Adafruit BusIO 1.17.4** and **Adafruit ST7735 and ST7789 Library 1.12.0**.
5. If Arduino IDE offers to install dependencies automatically, review the names and avoid installing duplicate copies.

These are the **versions confirmed in the successful LCD/encoder compilation**. Newer versions may work, but have not been verified against that build.

### Libraries included with Teensyduino

The same successful compilation also used these libraries from the Teensy 1.62.0 board package. **Do not install separate copies** unless troubleshooting identifies a specific need.

| Library | Version |
|---|---|
| USBHost_t36 | 0.2 |
| SdFat | 2.1.2 |
| SPI | 1.0 |
| Wire | 1.0 |
| EEPROM | 2.0 |

These are compilation dependencies, not necessarily features you need to configure or use directly.

*Screenshot to add: Library Manager with one of the Adafruit libraries and version selector.*

## 5. Download and extract the firmware

1. Open the [v1.2 GitHub release](https://github.com/MatWalshAU/ZBoard-SteelSeries-Merc-USB-Adapter/releases/tag/v1.2).
2. Expand **Assets** if necessary.
3. Download **Source code (zip)**.
4. Right-click the downloaded ZIP in Windows File Explorer and choose **Extract All**.
5. Open the extracted repository's **`firmware`** folder.

Choose the correct variant:

| Folder | Purpose |
|---|---|
| `Merc_Keyboard_Adapter` | Keyboard-only build without screen or encoder. |
| `Merc_Adapter_LCD_Encoder` | Full build with LCD, encoder and custom profile menus. |

### Firmware folder layout

Each sketch has a **flat folder structure**. All `.ino`, `.h` and `.cpp` source files for a variant are in the same folder as its matching `.ino` file. Do not create subfolders or move individual source files elsewhere.

```text
firmware/
  Merc_Keyboard_Adapter/
    Merc_Keyboard_Adapter.ino
    [any accompanying source files]
  Merc_Adapter_LCD_Encoder/
    Merc_Adapter_LCD_Encoder.ino
    DisplayMenu.h
    DisplayMenu.cpp
    ProfileManager.h
    ProfileManager.cpp
    Profiles.h
    [other accompanying source files]
```

The bracketed lines are explanatory placeholders, not filenames. **Keep every file included in the downloaded sketch folder.**

*Screenshot to add: Both firmware variant folders and the contents of the LCD sketch folder.*

## 6. Open the sketch

1. Open the folder for your chosen firmware variant.
2. Double-click its matching `.ino` file, or use **File > Open** in Arduino IDE.
3. Make sure the sketch and its associated `.h` and `.cpp` files remain together in the same folder.
4. For the LCD version, leave `Profiles.h` unchanged for the initial build. The supplied profiles use the stock mappings until customised.

**Expected result:** The sketch opens in Arduino IDE. Additional source files may appear as tabs.

## 7. Select the tested board settings

Open the **Tools** menu and set the following values:

| Arduino IDE setting | Tested value |
|---|---|
| **Board** | **Teensy 4.1** |
| **USB Type** | **Serial + Keyboard + Mouse + Joystick** |
| **CPU Speed** | **600 MHz** |
| **Optimize** | **Faster** |
| **Keyboard Layout** | **US English** |
| **Teensy board package** | **1.62.0** |

These settings were confirmed from the successful LCD/encoder compilation output, including `usb=serialhid`, `speed_600`, `opt_o2std` and `keys_en-us`.

**Port:** The port or device entry depends on your PC and connected Teensy. It is not a fixed value to copy from someone else's installation.

Do not change the optimisation setting to **Fastest** or **Faster with LTO** for the initial build. **Faster** is the known-working setting.

*Screenshot to add: Tools menu showing Teensy 4.1, USB Type, CPU Speed, Optimize and Keyboard Layout.*

## 8. Connect the Teensy and verify compilation

1. Connect the Teensy to your PC using its built-in **Micro-USB port** and a data-capable cable.
2. In Arduino IDE, click **Verify** (checkmark icon).
3. Wait for compilation to finish. The first compilation may take several minutes.
4. Read the output panel for errors.

**Expected result:** Compilation completes without errors. A summary of program memory usage is normal.

If you see `No such file or directory` referring to a library header, check the library names and versions in Section 4 before proceeding.

You may see the message:

```text
No key .pem file found, skipping .ehex encryption
```

**This is normal** for this build. A secure Teensy encryption key is not required.

*Screenshot to add: Successful Verify result.*

## 9. Upload the firmware

1. Keep the Teensy connected through its Micro-USB data cable.
2. Click **Upload** (right-arrow icon) in Arduino IDE.
3. Wait for compilation and the Teensy Loader process to complete.
4. If prompted, press the Teensy's **Program** button briefly **once**.
5. Wait for the Teensy to restart and run the new firmware.

**Expected result:** The upload completes without errors and the Teensy starts the selected firmware.

**Do not disconnect the Teensy during upload.**

*Screenshot to add: Successful Teensy Loader/upload result.*

## 10. First functional checks

Only connect the Merc after checking the USB Host wiring.

1. Connect the Merc to the adapter's **USB-A Host socket**.
2. Wait for the keyboard to be detected.
3. Open a blank text document and test ordinary typing.
4. Test several keys on the dedicated gaming pad.
5. Test the supported media and special keys.
6. For the LCD version, check that the display shows keyboard status and that the rotary encoder navigates the menus.
7. Disconnect and reconnect the Merc once and confirm normal operation resumes without stuck keys.

**Expected result:** Keyboard and supported gaming functions work through the adapter. The LCD version also responds to the encoder and shows its status and profile menus.

> **Compatibility:** The released v1.2 firmware was hardware-tested with an original Ideazon Merc. Consult the latest repository compatibility notes for other keyboard revisions.

## 11. Basic troubleshooting

| Problem | Check first |
|---|---|
| Teensy is not detected | Confirm the Micro-USB cable supports **data**. Try a direct PC USB port. |
| Teensy 4.1 not listed | Check the PJRC Boards Manager URL and Teensy package installation. |
| Missing library error | Check the exact library name and tested version in Section 4. |
| Upload does not begin | Check board selection; press **Program** once if requested. |
| LCD is blank | Disconnect power and check VCC, GND and LCD signal wiring. |
| Encoder does not respond | Disconnect power and check S1, S2, KEY and shared 3.3V/GND wiring. |
| Merc is not recognised | Disconnect power and verify the USB Host breakout wiring and supported device ID. |
| Some gaming keys differ | Check keyboard revision and firmware compatibility notes. |

Do not change wiring while powered. You do not need to disable Windows security features to compile or upload the firmware.

## 12. Next steps

- See the firmware README and `PROFILE_FORMAT.md` for custom profile configuration.
- Keep a copy of the downloaded release archive so you can restore the published firmware later.
- Return to [02. Electronics Assembly](02-ELECTRONICS-ASSEMBLY.md) for wiring reference.

---

## Draft publication checklist

- [ ] Add genuine Arduino IDE screenshots at the indicated locations.
- [ ] Confirm the exact source file inventory against the published v1.2 ZIP.
- [ ] Test the instructions on a clean Windows installation if possible.
- [ ] Check that the relative links work after uploading this file to `docs/`.

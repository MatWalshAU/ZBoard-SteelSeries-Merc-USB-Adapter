# 02. Electronics Assembly

**Merc USB Adapter | Beginner build guide | Draft for review**

This guide shows how to assemble the USB adapter. The **USB Host connection comes first**, because it is the only additional wiring needed for the keyboard-only version. The LCD and rotary encoder are optional additions for the full version.

> **Before powering anything:** Check all wiring carefully. Incorrect power or USB connections can damage the Teensy or connected equipment. A multimeter is recommended, but not required if you choose to proceed at your own risk. Never power a build with an uncertain connection or visible short.

## 1. Parts and preparation

See [01. Parts, Tools and Software](01-PARTS-AND-SOFTWARE.md). You will need a Teensy 4.1, USB-A female breakout, spare USB cable to cut, and a separate Micro-USB **data** cable for the PC. The full build also uses the DFRobot DFR0995 LCD and Core Electronics CE09436 encoder (or appropriately compatible alternatives).

Use a soldering iron suitable for electronics, electronics-grade solder, wire cutters, and **additional electronics-grade flux**. Even if your solder has flux inside it, applying a little separate no-clean flux usually makes soldering quicker and easier. Never use plumbing or acid flux. Work with ventilation and disconnect power before soldering.

## 2. Understand the two USB connections

- **PC side:** The Teensy's built-in Micro-USB socket connects to Windows with a normal USB data cable.
- **Merc side:** The Teensy's separate USB Host connection is wired to the USB-A female breakout. The Merc plugs into this socket.

![Rear of finished adapter showing both USB ports](../images/Merc_adapter_rear.jpg)

*The two external ports on the completed adapter.*

## 3. Prepare the wiring

1. Lay out the Teensy and USB breakout. For the LCD version, also lay out the screen and encoder.
2. Check the printed labels on each module. Similar-looking replacements can have different pinouts.
3. Cut wires long enough to fit the enclosure without strain.
4. Strip only enough insulation to make each joint. Keep loose strands away from neighbouring pins.
5. If using heat-shrink tubing, put it on the wire before soldering.

![Three printed enclosure parts](../images/Merc_adapter_printed_parts.jpg)

*The three enclosure pieces. Detailed fitting instructions belong in Document 3.*

## 4. First soldering task: USB Host cable and breakout

The USB Host wiring carries **VBUS, D-, D+ and GND**. The finished build's USB breakout uses these wire colours:

| Wire seen in this build | USB connection |
|---|---|
| Red | VBUS / USB power |
| White | D- |
| Green | D+ |
| Silver / bare | GND |

![USB-A breakout with four cable conductors](../images/Merc_adapter_usb_wiring.jpg)
![Teensy 4.1 USB Host solder connections](../images/Merc_adapter_teensy_USB.jpg)

*Teensy 4.1 USB Host connections, highlighted to show
GND, D+, D- and VBUS. Match these connections to the
USB-A breakout wiring shown above.*

*USB-A breakout in the completed build. These colours describe this particular cable, **not a guarantee for every USB cable**.*

1. Take the **spare USB cable**, not the one reserved for the PC connection.
2. Cut and carefully strip the end intended for the adapter's USB Host wiring.
3. Identify VBUS, D-, D+ and GND. **Do not rely on colour alone**. Check the cable or use a continuity meter if available.
4. Verify the Teensy 4.1 **USB Host** connection points and the breakout's actual labels before soldering. These are **not** the Teensy's normal Micro-USB connections.
5. Apply a little electronics-grade flux, solder each conductor to its verified connection and inspect for loose strands or solder bridges.
6. Insulate and secure the cable so it cannot pull on the solder joints.

**Still to verify before publication:** Exact Teensy USB Host pad-to-breakout wiring and the physical cable termination. Do not treat this draft as a complete pin-to-pin power wiring reference.

### Keyboard-only build

If you are building the **keyboard-only adapter**, you can skip the LCD and encoder sections below. Continue to **Section 7: Final inspection**, then use the keyboard-only firmware instructions in Document 4.

## 5. LCD wiring (full version only)

The tested DFRobot DFR0995 LCD uses these Teensy 4.1 signal pins:

### LCD Wiring (DFRobot DFR0995)

The LCD has eight connection pins labelled directly on its circuit board.

The table below uses the names printed on the LCD so you can
identify each connection easily.

| Printed LCD Pin | Firmware Name | Teensy 4.1 Connection |
|---|---|---|
| VCC | Power | 3.3V* |
| GND | Ground | GND |
| SCLK | SCLK | Pin 13 |
| MOSI | MOSI | Pin 11 |
| CS | CS | Pin 10 |
| RES | RST | Pin 9 |
| DC | DC | Pin 8 |
| BLK | BL | Pin 7 |

**Note:** Some names differ slightly from those used in the firmware:

- **RES** means Reset (`RST` in the firmware).
- **BLK** means Backlight (`BL` in the firmware).

*The VCC connection assumes your completed DFR0995 build uses
the Teensy's 3.3V supply. Confirm this before applying power.*

![LCD wiring showing the labelled connections](../images/Merc_adapter_lcd_wiring.jpg)

*LCD wiring in the completed adapter.*

![Teensy wiring close-up showing pins 1 through 12](../images/Merc_adapter_teensy_pins_1.jpg)

*Teensy wiring, first orientation.*

![Teensy rotated to show pin 13 and 3.3V](../images/Merc_adapter_teensy_pins_2.jpg)

*Teensy wiring, rotated 180 degrees. The photo includes pin 13 and the 3.3V area.*

## 6. Rotary encoder wiring (full version only)

The tested Core Electronics CE09436 rotary encoder uses:

| Encoder signal | Teensy pin |
|---|---|
| S1 | 2 |
| S2 | 3 |
| KEY / push button | 4 |
| Supply and GND | **Confirm against actual module and working build; 3.3V logic** |

Solder the three signal wires, inspect them and verify the supply and ground labels before connecting power. A similar incremental rotary encoder with a push button may work, but its pin arrangement, rotation direction or debounce behaviour may differ.

![Underside of rotary encoder showing soldered wires](../images/Merc_adapter_r_encoder_wiring.jpg)

*Encoder soldering from underneath.*

## 7. Final inspection

With **all USB cables disconnected**:

- Check each connection against the pin tables and close-up photographs.
- Look for solder bridges, loose wire strands and bare copper touching other pins.
- Make sure cables cannot be pulled out or pinched by the enclosure.
- Verify **power and ground** on the LCD, encoder and USB Host connection before connecting power.
- Confirm that the Merc USB Host socket and PC Micro-USB connection have not been confused.

A multimeter in continuity mode is **strongly recommended** for checking for accidental shorts. If you do not have one, proceeding is at your own risk; visual inspection alone cannot detect every wiring problem. If any power connection is uncertain, stop and ask someone experienced to check it.

![Electronics mounted inside the enclosure](../images/Merc_adapter_internal_mounted.jpg)

*The Teensy, LCD and rotary encoder mounted inside the enclosure before the magnetic cover is closed.*

## 8. What comes next

After the wiring has been checked, follow [04. Firmware Installation](04-FIRMWARE-INSTALLATION.md) to install Arduino IDE, compile and flash the correct firmware variant, and test the adapter.

![Finished adapter with screen and rotary encoder](../images/Merc_adapter_finished.jpg)

*Completed LCD and encoder version.*

---

## Items to confirm before publishing this guide

- [ ] Exact USB Host pad/pin connections and cable termination at the Teensy.
- [ ] LCD power and ground connections and supply voltage.
- [ ] Encoder power and ground connections.
- [ ] Whether the photos show all connections clearly enough for a beginner.
- [ ] Physical wiring and mounting method, including strain relief.

**Image paths:** These Markdown links assume this document lives in `docs/` and the images are in the repository's root `images/` folder. If the document is stored elsewhere, the relative paths must change.

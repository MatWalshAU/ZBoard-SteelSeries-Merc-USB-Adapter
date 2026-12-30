# 02. Electronics Assembly

**Merc USB Adapter | Beginner Build Guide**

This guide covers the electronics assembly for the Merc USB adapter. The **USB Host connection is first**, because it is the only additional wiring needed for the keyboard-only version. The LCD and rotary encoder are optional for the full version.

> **Before applying power:** Incorrect wiring can damage the Teensy, keyboard, display or computer. Carefully inspect every connection. A multimeter is strongly recommended, but if you proceed without one, you do so at your own risk. **Never power an assembly with a suspected short or an uncertain power connection.**

## 1. Parts and preparation

See [01. Parts, Tools and Software](01-PARTS-AND-SOFTWARE.md).

For either version, you need:

- Teensy 4.1
- USB-A female breakout
- Spare USB cable to cut and wire to the USB Host connection
- Separate USB-A to Micro-USB **data** cable to connect the Teensy to the PC
- Insulated wire, solder, soldering iron, wire cutters and strippers
- **Additional electronics-grade flux**, preferably no-clean

For the full LCD version, you also need:

- DFRobot DFR0995 LCD (or a suitably compatible alternative)
- Core Electronics CE09436 rotary encoder with push-button (or a suitably compatible alternative)

### A soldering tip worth following

**Use a small amount of additional electronics-grade flux on each joint, even if your solder contains flux.** It helps the solder flow and usually makes soldering quicker and easier, especially for beginners. A flux pen or syringe works well. **Never use plumbing or acid-based flux.** Work in a ventilated area, keep the hot iron in its stand, and disconnect all USB power before making or changing connections.

## 2. Understand the two USB connections

- **PC side:** The Teensy's built-in **Micro-USB socket** connects to the PC using a normal USB data cable.
- **Merc side:** The Teensy's separate **USB Host** connection is wired to the USB-A female breakout, into which the Merc plugs.

![Rear of the completed adapter showing both USB ports](../images/Merc_adapter_rear.jpg)

*Rear of the finished adapter showing the two external USB connections.*

## 3. Prepare the wiring

1. Lay out the Teensy and USB-A breakout. For the LCD version, also lay out the screen and rotary encoder.
2. Check the labels printed on each board. Similar-looking modules may have different pin arrangements.
3. Cut connecting wires long enough to reach comfortably without being stretched inside the enclosure.
4. Strip only enough insulation to make each solder joint. Keep loose strands away from neighbouring connections.
5. If using heat-shrink tubing, slide it onto the wire **before** soldering.

## 4. First soldering task: USB Host cable and breakout

The USB Host connection needs four electrical connections: **VBUS, D-, D+ and GND**.

The cable used in this completed build has the following colours:

| Cable colour in this build | USB connection |
|---|---|
| Red | VBUS / USB power |
| White | D- |
| Green | D+ |
| Silver / bare | GND |

**Important:** These colours describe this particular cable. Do not assume every USB cable uses identical colours. Verify your own cable's connections, ideally with a multimeter in continuity mode.

![USB-A breakout with four wires connected](../images/Merc_adapter_usb_wiring.jpg)

*USB-A breakout showing the red VBUS, white D-, green D+ and silver GND conductors.*

![Annotated Teensy 4.1 USB Host connections](../images/Merc_adapter_teensy_USB.jpg)

*Teensy USB Host connection area. The first of the five highlighted positions is **unused**. The remaining four are labelled **GND, D+, D- and VBUS**. Follow the labels and orientation in the photograph, not an assumed left-to-right order.*

### Steps

1. Take the **spare USB cable** intended for the Merc-side connection, not the Micro-USB cable reserved for the PC.
2. Cut and carefully strip the end you intend to wire to the adapter.
3. Identify the conductors for VBUS, D-, D+ and GND. Do not rely on wire colour alone.
4. Compare the USB-A breakout photograph with the annotated Teensy USB Host photograph. Identify the matching signal labels on both ends.
5. **Leave the first highlighted Teensy position unconnected.** Connect only the four labelled USB Host signals to their matching breakout signals.
6. Apply a little electronics-grade flux and solder one wire at a time.
7. Check for solder bridges, loose strands and wires touching neighbouring pads.
8. Insulate and secure the cable so that movement cannot pull on the solder joints.

**Do not power the adapter until you are confident the USB Host power and ground connections are correct.** The annotated photograph is the wiring reference for this particular build; if your Teensy or breakout differs, check its actual pinout before soldering.

### Keyboard-only build

If you are building the **keyboard-only version**, the USB Host connection is the only additional hardware wiring required. **Skip Sections 5 and 6**, continue with **Section 7: Final inspection**, and use the keyboard-only firmware instructions in Document 4.

## 5. LCD wiring (full version only)

The DFRobot DFR0995 used in this project has eight pins labelled on the circuit board. The table uses those **printed labels**, with the corresponding firmware names where they differ.

| Printed LCD pin | Firmware name | Teensy 4.1 connection |
|---|---|---|
| VCC | Power | **3.3V** |
| GND | Ground | **GND** |
| SCLK | SCLK | Pin **13** |
| MOSI | MOSI | Pin **11** |
| CS | CS | Pin **10** |
| RES | RST | Pin **9** |
| DC | DC | Pin **8** |
| BLK | BL | Pin **7** |

- **RES** is the reset connection (`RST` in the firmware).
- **BLK** is the backlight connection (`BL` in the firmware).

### Shared power and ground connections

In the completed adapter, the LCD and rotary encoder share their power and ground connections.

- Join both VCC/supply wires and solder them together to the Teensy's 3.3V connection.
- Join both GND wires and solder them together to the Teensy's GND connection.

Make sure these joints are properly soldered and insulated. The 3.3V and GND connections must never touch each other.

1. Find each label on the LCD module.
2. Connect the corresponding wire to the Teensy pin shown in the table.
3. Apply a little flux and solder one connection at a time.
4. Inspect each joint before moving to the next.
5. Connect LCD VCC to the shared **3.3V** supply connection and GND to the Teensy ground connection.

![LCD module with soldered coloured wires](../images/Merc_adapter_lcd_wiring.jpg)

*LCD wiring on the completed adapter. Use the printed pin labels as your primary reference.*

**Alternative displays:** The DFR0995 is the model used here, not the only display that might work. Other modules may need different wiring, supply voltage, controller settings or firmware changes. Beginners are encouraged to use the documented model.

## 6. Rotary encoder wiring (full version only)

The tested Core Electronics CE09436 rotary encoder uses the following connections:

| Encoder signal | Teensy 4.1 connection |
|---|---|
| S1 | Pin **2** |
| S2 | Pin **3** |
| KEY / push button | Pin **4** |
| Supply | **3.3V**, shared with LCD VCC |
| GND | **GND** |

1. Identify the encoder module's signal, power and ground labels.
2. Connect S1 to pin 2, S2 to pin 3 and KEY to pin 4.
3. Join the encoder's supply wire with the LCD VCC wire at the Teensy's **3.3V** connection, as in the completed build.
4. Connect encoder GND to Teensy GND.
5. Inspect each solder joint and make sure no wires are loose or touching neighbouring connections.

![Underside of rotary encoder showing soldered connections](../images/Merc_adapter_r_encoder_wiring.jpg)

*Underside of the rotary encoder in the completed build.*

**Alternative encoders:** A similar incremental quadrature encoder with a push-button may work, but check its pinout and signal voltage. Direction and button behaviour may need adjustment.

## 7. Final inspection

With **all USB cables disconnected**:

- Check every wire against the tables and photographs.
- Look for solder bridges, stray wire strands and exposed copper touching other connections.
- Check that the USB Host's VBUS, D-, D+ and GND wires are correctly matched and the unused position is left empty.
- For the LCD version, check that both module supply wires share the **Teensy 3.3V** connection, and that both modules have ground connections.
- Check that cables will not be pulled tight or pinched during enclosure assembly.
- Confirm the PC-side Micro-USB and Merc-side USB Host connections have not been confused.

A multimeter in continuity mode is **strongly recommended** for checking connections and accidental shorts before applying power. If you do not have one, proceeding is at your own risk. A visual inspection cannot detect every wiring problem. **If you suspect a short or are unsure about a power connection, do not plug the adapter in.**

### Final Teensy wiring reference

These two photographs show the completed Teensy wiring from different orientations. They are useful for checking **all** the connections, not just the LCD.

![Teensy wiring close-up showing pins 1 through 12](../images/Merc_adapter_teensy_pins_1.jpg)

*Teensy wiring, first orientation, showing the side with pins 1 through 12.*

![Teensy wiring close-up rotated 180 degrees](../images/Merc_adapter_teensy_pins_2.jpg)

*Teensy rotated 180 degrees, showing connections around pin 13 and the 3.3V supply.*

![Electronics mounted inside the enclosure](../images/Merc_adapter_internal_mounted.jpg)

*The Teensy, LCD and rotary encoder mounted inside the enclosure before closing the magnetic cover. The enclosure assembly is covered in Document 3.*

## 8. What comes next

Once the electronics have been checked, follow [04. Firmware Installation](04-FIRMWARE-INSTALLATION.md) to install Arduino IDE and Teensy support, compile and upload the correct firmware variant, and test the adapter.

![Completed Merc USB adapter with LCD and encoder](../images/Merc_adapter_finished.jpg)

*Completed LCD and rotary encoder version.*

---

## Final publication checks

- [ ] Confirm the annotated USB Host photograph is readable at GitHub's normal display size.
- [ ] Confirm the physical ground connections are clearly visible or add a close-up.
- [ ] Confirm the wiring photos and captions match the finished working build.
- [ ] Confirm that the relative image links render from the `docs/` directory.

# 02. Electronics Assembly

**Merc USB Adapter | Beginner Build Guide | Draft for review**

This guide covers the physical wiring and soldering of the adapter. It assumes you have little or no electronics experience. The photographs will be added from the actual completed build before publication.

> **Important:** The wiring table below reflects the known Teensy 4.1 firmware pin assignments. The exact USB-A breakout wiring, power connections and physical assembly method must be checked against the finished hardware before this document is used as a final build guide. **Do not apply power to an unverified assembly.**

## 1. Before starting

You will need the parts and tools from [01. Parts, Tools and Software](01-PARTS-AND-SOFTWARE.md):

- Teensy 4.1 (the version without Ethernet hardware is suitable)
- DFRobot DFR0995 LCD, or an electrically and firmware-compatible alternative
- Core Electronics CE09436 rotary encoder with push-button, or a compatible alternative
- USB-A female breakout
- A spare USB cable to cut for the USB Host connection
- A separate USB-A to Micro-USB **data** cable for the PC connection
- Insulated wire, soldering iron, electronics-grade solder and **additional electronics-grade flux**
- Wire cutters/strippers and a safe soldering-iron stand

**Do not connect either USB cable to the PC yet.**

### Beginner safety

- A soldering iron is hot enough to burn skin and damage plastic. Always return it to its stand.
- Work with good ventilation and avoid breathing solder fumes.
- Disconnect all power before soldering, moving wires or correcting a joint.
- Never use plumbing or acid-based flux on electronics.
- Check the labels on the actual modules. Similar-looking boards may have different pin arrangements.
- If a power connection is uncertain, stop and get it checked before connecting USB power.

## 2. Strong recommendation: use separate flux

**Use a little additional electronics-grade, preferably no-clean flux on each joint, even if your solder already has flux inside it.** This makes solder flow more easily and can greatly reduce the time spent heating a connection. A flux pen or syringe is convenient. Use only a small amount.

A good joint should be smooth and firmly attached. If two neighbouring pads have been accidentally joined by solder, correct the bridge before proceeding.

**Photo to add:** Close-up of a good joint next to an example of a solder bridge.

## 3. Understand the two USB connections

The Teensy has two different USB roles:

1. **PC connection:** The Teensy's built-in **Micro-USB socket** connects to the computer with a normal data cable.
2. **Merc connection:** The Teensy's separate **USB Host** connection goes to the **USB-A female breakout**, where the Merc plugs in.

The spare USB cable is cut and prepared for the second connection. **Do not confuse the host connection with the Micro-USB socket.**

**Photo to add:** Teensy 4.1 showing its Micro-USB socket and the separate USB Host connection location.

## 4. Known signal wiring reference

These are the firmware pin assignments for the tested LCD/encoder build. Pin numbers refer to the **Teensy 4.1**.

### LCD (DFRobot DFR0995)

| LCD signal | Teensy 4.1 pin | What it does |
|---|---|---|
| CS | 10 | Selects the display |
| DC | 8 | Tells the display whether data or commands are being sent |
| RST | 9 | Resets the display |
| BL | 7 | Backlight control |
| SCLK / SCK | 13 | SPI clock |
| MOSI / SDA | 11 | SPI data from Teensy to display |
| Power and GND | **Verify against actual module and build** | Do not guess voltage or pin positions |

**Important:** An alternative LCD may use different pin labels, a different controller or different supply requirements. It is not automatically interchangeable simply because it looks similar.

**Photo to add:** LCD front and back with its actual connector labels visible.

### Rotary encoder (Core Electronics CE09436)

| Encoder signal | Teensy 4.1 pin | What it does |
|---|---|---|
| S1 / A | 2 | Rotation signal 1 |
| S2 / B | 3 | Rotation signal 2 |
| KEY / SW | 4 | Push-button signal |
| Supply and GND | **Verify against actual module and build** | The known build uses 3.3 V logic; check the module labels and wiring |

A similar incremental encoder with a push-button should be usable, but its pinout and rotation direction may differ. Some encoder modules need different pull-up or debounce handling.

**Photo to add:** Encoder module showing the labelled pins.

### USB-A breakout

The USB Host connection requires **VBUS/power, GND, D+ and D-** to be correctly connected between the Teensy USB Host interface and the USB-A socket.

**Final pin-to-pin table pending verification of the actual breakout and cable.** USB cable wire colours are often conventional but **must not be treated as proof of a conductor's function**. Do not connect the host cable by colour alone.

**Photo to add:** Both sides of the actual USB-A breakout, with its pin labels and the prepared cable visible.

## 5. Prepare the components

1. Lay the Teensy, display, encoder and USB-A breakout on a clean surface.
2. Compare them with the photos in this guide. Check that the pin labels match.
3. Decide how long the connecting wires need to be so they can fit inside the enclosure without being pulled tight.
4. Cut and strip one wire at a time. Expose only enough conductor for the solder joint.
5. If using heat-shrink tubing, slide it onto the wire **before** soldering the connection.

**Photo to add:** Components laid out in their intended enclosure positions.

## 6. Prepare the USB Host cable and breakout

This is the connection where a wiring error could damage hardware. The final version of this section will include close-up photographs and a verified pin-to-pin table.

1. Choose the spare USB cable intended for the **Merc USB Host connection**, not the cable used to connect the Teensy to the PC.
2. Cut off the end that will be replaced by the breakout wiring.
3. Carefully remove a short section of outer insulation without nicking the inner conductors.
4. Identify the conductors for **VBUS, GND, D+ and D-** using the cable and connector documentation or a continuity check. **Do not assume colours are correct.**
5. Verify the Teensy USB Host pad/pin assignments and the USB-A breakout labels against the actual parts.
6. Solder and insulate the connections only after those assignments have been confirmed.
7. Ensure no bare conductors can touch neighbouring connections or the enclosure.

**Do not power the adapter if the USB Host power or data wiring is uncertain.** If you cannot verify it, ask someone with electronics experience to check it.

**Photos to add:** Cut cable, identified conductors, breakout connections, Teensy host connection and insulated final assembly.


**Keyboard-only build:** Once the USB Host wiring is complete and verified, you can skip Sections 7 and 8. You do not need the LCD or rotary encoder. Continue with the final inspection and then follow the keyboard-only firmware instructions in Document 4.

## 7. Solder the LCD connections (LCD version only)

1. Find the LCD's **CS** connection and Teensy pin **10**.
2. Apply a little electronics flux to the joint.
3. Solder the connecting wire, keeping it clear of neighbouring pins.
4. Continue with **DC to 8**, **RST to 9**, **BL to 7**, **SCLK to 13** and **MOSI to 11**.
5. Inspect each joint before moving to the next.
6. **Do not connect the LCD power wires until its exact supply pins and voltage have been confirmed from the module and completed build.**

**Photo to add:** Finished LCD signal wiring, close enough to read the Teensy pin numbers.

## 8. Solder the rotary encoder connections (LCD version only)

1. Connect encoder **S1** to Teensy pin **2**.
2. Connect **S2** to pin **3**.
3. Connect **KEY** to pin **4**.
4. Inspect each joint for loose strands or solder bridges.
5. Connect supply and ground **only after verifying the module's labels and the completed build wiring**.

**Photo to add:** Encoder wiring at both ends.

## 9. Inspect the finished electronics

Before plugging anything in:

- Check every signal wire against the tables and photographs.
- Look for solder bridges, loose wire strands and exposed copper.
- Check that no wires are pinched or under tension.
- Check that all power and ground connections are correct.
- Confirm the USB Host and PC USB connections have not been mixed up.

**A multimeter with continuity mode is strongly recommended** to check connections and unintended shorts. We will include a simple optional multimeter checklist with photographs in the final guide. If you do not have one, proceeding is at your own risk. A careful visual inspection helps, but cannot reliably detect every wiring fault.

**Stop if you see any possible short or are unsure about a power connection.**

## 10. First power-up and next steps

The first power-up should be performed **only after the full wiring, including power and USB Host wiring, has been verified**.

The next guide, [04. Firmware Installation](04-FIRMWARE-INSTALLATION.md), will cover installing Arduino IDE, selecting Teensy 4.1, compiling the correct firmware variant, uploading it and checking the LCD and keyboard functions.

Do not connect the Merc keyboard or assume the adapter is ready for use until those checks are complete.

---

## Draft review items before publication

- [ ] Confirm the physical assembly method (direct wires, headers, or a mounting board).
- [ ] Confirm LCD supply voltage and exact power/GND pins.
- [ ] Confirm encoder supply/GND pins and any module-specific wiring.
- [ ] Confirm the Teensy USB Host connection and actual USB-A breakout pinout.
- [ ] Confirm how the spare USB cable is cut, routed and secured.
- [ ] Add actual build photos at the marked locations.
- [ ] Add a simple optional multimeter checklist once the power wiring is verified.
- [ ] Verify all instructions against the finished working adapter.

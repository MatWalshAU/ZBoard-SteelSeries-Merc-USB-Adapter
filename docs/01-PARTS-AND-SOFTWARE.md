# 01. Parts, Tools and Software

**Merc USB Adapter: Beginner Build Guide**  

This is the shopping and preparation checklist for building the Merc USB adapter for modern Windows systems without the original Z Engine driver. It covers the full version with the LCD and rotary encoder. A simpler keyboard-only firmware variant is also available.

## 1. Main electronic parts

| Qty | Part | Purpose | Notes |
|---|---|---|---|
| 1 | **Teensy 4.1** development board | Runs the adapter firmware | The version **without Ethernet/network hardware** is suitable; no network connection is required. Other boards would require firmware and wiring changes. |
| 1 | **Core Electronics CE09241 USB-A female breakout** | Connects the Merc keyboard to the Teensy's USB Host interface | **The Core Electronics CE09241 is the model used in the tested build. A similar USB-A female breakout may be used, provided its pinout, mounting arrangement and electrical connections are compatible. Check the VBUS, D-, D+ and GND connections before soldering.** |
| 1 | **LCD VERSION - DFRobot DFR0995** 1.47-inch LCD module, or a compatible alternative | Displays status and profile menus | This is the model used in the project, **not the only possible display**. An alternative needs compatible interface, controller, voltage, resolution and firmware support; it may require code or wiring changes. |
| 1 | **LCD VERSION - Core Electronics CE09436** rotary encoder module, or a similar encoder | Navigates the LCD menus | A comparable incremental quadrature encoder **with push-button** should be suitable if its electrical connections and signal levels match. Pinout, direction or debounce behaviour may require adjustment. |
| As needed | Insulated hookup wire | Connects the modules | Short, flexible wire is easier to route inside the case. |
| 1 | **USB-A to Micro-USB data cable** | Connects the Teensy 4.1 to the PC | Teensy 4.1 uses Micro-USB. Use a data-capable cable, not a charge-only cable. If using a different board, check its connector. |
| 1 | **Spare USB cable to cut and prepare** | Wires the Teensy USB Host connection to the USB-A female breakout | Choose a cable with suitable conductors for USB power, ground and data; cut one end for wiring. Verify conductors rather than relying on wire colours. This cable is separate from the PC connection cable. |

**Alternative modules:** The DFR0995 LCD and CE09436 encoder are the known build references. Similar parts may work, but they have **not automatically been tested** with this firmware. Beginners will have the easiest build using the listed models.

**Before ordering:** The Teensy 4.1's USB Host connection is separate from its normal USB connection to the PC. The host breakout must be wired to the correct host pads/pins. Do not connect it to arbitrary USB or power pins.

### Additional Assembly Materials

The final quantity and type depend on how the board is physically assembled:

- Pin headers or connectors, if used.
- Heat-shrink tubing or other insulation for exposed joints.
- Cable ties or other wire management, if needed.
- Any mounting hardware used in the enclosure.

## 2. Soldering materials

| Item | Priority | Notes |
|---|---|---|
| Temperature-controlled soldering iron with a fine tip | Required | A stable iron is easier for beginners than a basic fixed-temperature tool. |
| Electronics-grade solder | Required | Use solder intended for electronic circuit boards. |
| **Separate electronics-grade flux, preferably no-clean** | **Strongly recommended** | A flux pen or syringe makes application easy. |
| Wire cutters and wire strippers | Required | Use sizes suitable for small hookup wire. |
| Soldering-iron stand and tip cleaner | Required | Keep the hot iron secure and its tip clean. |
| Helping hands or PCB holder | Recommended | Keeps parts steady while soldering. |
| Solder wick or desoldering tool | Recommended | Useful for correcting mistakes. |
| Eye protection and good ventilation / fume extraction | Strongly recommended | Avoid breathing soldering fumes. |

### Soldering tip: Use extra flux

**I strongly recommend applying a small amount of separate electronics-grade flux to each joint, even when the solder contains flux.** It helps solder flow and makes neat connections quicker and easier, especially for beginners. Do **not** use plumbing or acid-based flux.

## 3. Checking your work

| Tool | Priority | Purpose |
|---|---|---|
| Multimeter with continuity mode | Recommended | Checks connections and helps identify accidental shorts before power is applied. |
| Bright desk light or magnifier | Recommended | Helps inspect small solder joints. |

You can follow the photographic instructions without advanced electronics knowledge. A multimeter is strongly encouraged, but the guide will explain visual checks as well. **Skipping electrical checks is at your own risk:** incorrect wiring can damage the Teensy, display, keyboard or PC. If any power connection is uncertain or you see a possible short, **do not plug it in** until the problem is resolved. Asking someone experienced to inspect the assembly is a good alternative.

Always disconnect USB power before soldering or changing connections.

## 4. Enclosure and 3D printing

The enclosure is optional for bench testing but recommended for a finished adapter.

- Download the enclosure files from this repository's enclosure section.
- The project provides editable **OpenSCAD** source and printable **STL** files.
- The tested design was prepared for **PETG** printing.
- The enclosure uses a removable magnetic bottom cover and printed retaining parts.

### Enclosure Hardware and Fasteners

The V7 enclosure requires the following additional components:

| Quantity | Component | Purpose |
|---|---|---|
| 2 | M2 × 5 mm screws | LCD mounting |
| 2 | M2 heat-set inserts, 3.5 mm OD × 3 mm long | LCD mounting |
| 2 | M2.5 × 7 mm screws | Teensy retaining tabs |
| 2 | M2.5 heat-set inserts, 3.5 mm OD × 3 mm long | Teensy retaining tabs |
| 2 | M3 screws, length selected to suit PCB thickness | USB-A breakout mounting |
| 2 | M3 heat-set inserts, 4 mm OD × 4 mm long | USB-A breakout mounting |
| 4 | Neodymium disc magnets, 5 × 1 mm | Bottom cover |
| 4 | Neodymium disc magnets, 4 × 2 mm | Main enclosure body |
| 1 | Original rotary encoder retaining nut | Encoder mounting |

**Important:** Heat-set inserts vary between manufacturers.
Check their dimensions against the printed enclosure before
installation.

The M3 screw length must be selected to suit the actual USB-A
breakout PCB and insert depth. Do not use screws that bottom
out or damage the printed mounting posts.

See [03. Enclosure Assembly](03-ENCLOSURE-ASSEMBLY.md)
for installation instructions.

If you do not own a 3D printer, a local printing service or someone in the community may be able to print the STL files.

## 5. Free software

| Software | Needed for | Where to get it |
|---|---|---|
| **Arduino IDE 2.x** | Opening, compiling and uploading the firmware | [Official Arduino download](https://www.arduino.cc/en/software) |
| **Teensy board support for Arduino IDE** | Adds Teensy 4.1 board definitions and upload tools | [PJRC Teensy software instructions](https://www.pjrc.com/teensy/td_download.html) |
| **Firmware source files** | The adapter program | [Project GitHub repository](https://github.com/MatWalshAU/ZBoard-SteelSeries-Merc-USB-Adapter) |
| **OpenSCAD** | Editing the enclosure design, only if desired | [OpenSCAD](https://openscad.org/) |
| **Slicer software** | Preparing STL files for a 3D printer, only if printing yourself | Use the slicer appropriate to your printer. |

**Required Arduino libraries:** The LCD/encoder firmware uses the Teensy USB Host library and display-related libraries. The exact library names, installation methods and tested versions will be listed and verified in **04. Firmware Installation** before the guide is published. Do not guess library names from similarly named packages.

### Firmware choices

- **`Merc_Keyboard_Adapter`**: Keyboard-only version, without LCD/encoder features.
- **`Merc_Adapter_LCD_Encoder`**: Full LCD, encoder and profile-menu version, released as firmware **v1.2**.

Download the published source from the [v1.2 release](https://github.com/MatWalshAU/ZBoard-SteelSeries-Merc-USB-Adapter/releases/tag/v1.2). The firmware installation guide will show which sketch to open and the exact Arduino IDE settings.

## 6. Before you begin

- Check that you have the correct modules and connectors before soldering.
- Read **02. Electronics Assembly** all the way through before applying power.
- Work on a clear, well-lit surface.
- Keep the Teensy disconnected from the PC while wiring.
- Check the orientation of every connector and the location of power and ground connections.
- Never force a connector that does not fit.
- Take your time. The photographs in the assembly guide will show each connection.

## 7. Next guides

1. **01. Parts, Tools and Software** (this document)
2. **02. Electronics Assembly**: Wire and solder the adapter.
3. **03. Enclosure Assembly**: Print and assemble the case.
4. **04. Firmware Installation**: Install Arduino IDE and Teensy support, compile, upload and test the firmware.

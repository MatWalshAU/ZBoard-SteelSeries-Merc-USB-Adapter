# SteelSeries Merc USB Adapter: OpenSCAD Enclosure Source

## Overview

This directory contains the editable **V7 OpenSCAD enclosure design** for the SteelSeries Merc USB Compatibility Adapter.

- **Source:** `Merc_USB_Adapter_Enclosure.scad`
- **Developed with:** OpenSCAD 2021.01
- **License:** GNU General Public License v3.0 (GPL-3.0)

The enclosure accommodates a PJRC Teensy 4.1 (without headers), DFRobot DFR0995 1.47-inch LCD, Core Electronics CE09436 rotary encoder and Core Electronics CE09241 USB-A breakout. It has an angled top panel, rear USB connections and a removable magnetic bottom cover.

## Printable Components

The design provides five individually exportable parts:

| `print_part` value | Component | Purpose |
|---|---|---|
| `"body"` | Body | Main enclosure housing |
| `"top"` | Top | Angled LCD and encoder panel |
| `"bottom"` | Bottom | Removable magnetic cover and electronics mounting base |
| `"tab_left"` | Left retaining tab | Secures the Teensy |
| `"tab_right"` | Right retaining tab | Secures the Teensy |

## Software and Opening the Model

The source was developed with **OpenSCAD 2021.01**. Other versions may work, but have not been specified as tested here.

1. Open `Merc_USB_Adapter_Enclosure.scad` in OpenSCAD.
2. Use **F5** for a fast preview.
3. Use **F6** to render the selected geometry.

## Main View and Export Controls

Three controls govern viewing, part selection and debugging:

### `view_mode`

| Value | Purpose |
|---|---|
| `"assembled"` | Show components in their assembled positions |
| `"exploded"` | Separate components for inspection |

### `print_part`

| Value | Purpose |
|---|---|
| `"all"` | Show all components |
| `"body"` | Select the main body |
| `"top"` | Select the top panel |
| `"bottom"` | Select the bottom cover |
| `"tab_left"` | Select the left Teensy tab |
| `"tab_right"` | Select the right Teensy tab |

### `debug_mode`

| Value | Purpose |
|---|---|
| `false` | Normal display without overlap diagnostics |
| `true` | Highlight geometry overlap conflicts in red |

Use the assembled or exploded view to inspect fit and positioning. Use an individual `print_part` selection when preparing an STL export.

## Exporting STLs

**The model automatically places each individually selected printable component in its intended print orientation.** You do not need to rotate the geometry manually in OpenSCAD before export.

1. Open the source in OpenSCAD.
2. Set `debug_mode` to `false`.
3. Set `print_part` to one of `"body"`, `"top"`, `"bottom"`, `"tab_left"` or `"tab_right"`.
4. Press **F6** to render.
5. Choose **File → Export → Export as STL**.
6. Name the STL for the selected part and repeat for the other four parts.

For example, select the main body with:

```scad
print_part = "body";
debug_mode = false;
```

These are the selection values; edit the corresponding existing assignments in the source rather than adding duplicate variables.

**Do not export `print_part = "all"` as a single printable STL.** Export the five parts separately. The top panel is oriented flat for its individual STL export, even though it sits at an angle in the assembled view.

Ready-to-print exports are available in [`../stl/`](../stl/).

## Design Dimensions

| Property | V7 value |
|---|---:|
| Width | 85 mm |
| Depth | 75 mm |
| Front height | 20 mm |
| Rear height | 51 mm |
| Top slope | Approximately 22.5° |
| Outer corner radius | 4 mm |
| Main wall thickness | 2.5 mm |
| Top panel thickness | 3 mm |
| Bottom cover thickness | 2.5 mm |
| Exterior lid chamfer | 1 mm |
| LCD opening chamfer | 1 mm |
| Bottom alignment ridge height | 5 mm |
| Bottom alignment ridge thickness | 2 mm |

The Teensy end stop extends 4 mm from the bottom alignment ridge. Dimensions are in millimetres unless otherwise noted.

## Customising the Design

The source contains numerous parameters, mostly organised into commented groups explaining their purpose. Review the relevant group before changing a value. Parameter names beyond the three main controls are documented in the source itself rather than duplicated here.

Possible adjustments include:

- Enclosure dimensions, wall thickness, corner radii and chamfers.
- LCD and encoder openings and mounting geometry.
- Teensy cradle, end stop and retaining tabs.
- USB-A breakout mounting and rear connector clearances.
- Heat-set insert pilot holes and mounting bosses.
- Magnet pockets and bottom-cover alignment features.
- Print tolerances and component clearances.

Changing one dimension can affect nearby mounting geometry, wall thickness or component fit. Inspect the assembled and exploded views after changes; use `debug_mode = true` to examine highlighted overlaps.

### Heat-Set Inserts and Fasteners

The supplied STLs were designed around the following available hardware:

| Location | Insert | Diameter × length | Matching screws |
|---|---|---|---|
| LCD | M2 | 3.5 × 3 mm | M2 × 5 mm |
| Teensy retaining tabs | M2.5 | 3.5 × 3 mm | M2.5 × 7 mm |
| USB-A breakout | M3 | 4 × 4 mm | M3, length to suit mounting |

The LCD PCB holes accommodate **M2 screws**, so do not simply increase the LCD screw diameter without changing the mounting arrangement.

These insert sizes were chosen to suit the parts available during development. If using other inserts, adjust the relevant pilot holes, depths, boss dimensions and screw clearances in OpenSCAD, then regenerate the affected STL files.

### Magnetic Bottom Cover

The original design uses four **5 × 1 mm** neodymium disc magnets in the bottom cover and four **4 × 2 mm** discs in the main body. Modify the pocket geometry if using other magnets. Check polarity before assembly.

## Printing and Assembly

For the five STL files, tested PETG slicer settings, full bill of materials and assembly instructions, see the [STL README](../stl/README.md).

If you do not need to customise the geometry, use the supplied STL files directly.

## Contributing

Community modifications and improvements are welcome. When sharing an enclosure modification, include the corresponding editable OpenSCAD source so others can inspect and adapt it.

## License

This source is part of **ZBoard-SteelSeries-Merc-USB-Adapter**, distributed under **GNU GPL v3.0**. See the repository's [LICENSE](../../LICENSE) file for the full terms.

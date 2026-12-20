# SteelSeries Merc USB Adapter: 3D-Printed Enclosure

## Overview

This directory contains ready-to-print STL files for the **V7 enclosure** of the SteelSeries Merc USB Compatibility Adapter.

The enclosure houses a Teensy 4.1, a 1.47-inch LCD, a rotary encoder and a USB-A breakout for connecting the SteelSeries Merc keyboard.

Features include:

- Compact, angled desktop enclosure.
- LCD and rotary encoder mounted in the top panel.
- Rear-facing USB connections.
- Removable magnetic bottom cover with alignment ridge.
- Removable Teensy retaining tabs.
- Rounded corners and chamfered edges.
- FDM-friendly printed components.

Approximate footprint: **85 mm wide × 75 mm deep**.

## 1. Required Printed Parts

Print **one of each** of these five parts:

| Part | Purpose |
|---|---|
| Body | Main enclosure housing |
| Top | Angled panel for the LCD and encoder |
| Bottom | Removable magnetic cover and electronics mounting base |
| Left Teensy retaining tab | Secures one side of the Teensy |
| Right Teensy retaining tab | Secures the opposite side |

All five parts are supplied as separate STL files. The top panel is modelled flat for STL export; the OpenSCAD assembly preview positions it at its installed angle.

## 2. Tested Print Settings

The following settings were used for PETG printing of the V7 enclosure:

| Setting | Tested value |
|---|---|
| Material | PETG, preferably matte black |
| Layer height | **0.2 mm** |
| Bottom solid layers | **3** |
| Top solid layers | **4** |
| Perimeters / walls | **2** |
| Infill pattern | **Gyroid** |
| Infill density | **8%** |
| Support style | **Organic / Tree** |
| Support placement | **Build plate only** |

These are tested settings, not universal requirements. Adapt temperatures, speeds, cooling and other slicer settings to your printer and filament.

Check dimensional accuracy around the insert holes, magnet pockets, LCD mounting points, USB openings and bottom alignment ridge. Use the supplied STL orientations where practical.

## 3. Required Electronics

| Quantity | Component | Model / specification |
|---:|---|---|
| 1 | Microcontroller | PJRC Teensy 4.1, without headers |
| 1 | LCD | DFRobot DFR0995, 1.47-inch, 172 × 320, ST7789V3 |
| 1 | Rotary encoder | Core Electronics CE09436 |
| 1 | USB-A female breakout | Core Electronics CE09241 |
| 1 | Shielded USB Host cable | Approximately 75 mm |
| As required | Hookup wire | 30 AWG stranded |

The printed geometry was designed around these particular components. Substitutions may require editing the OpenSCAD source.

## 4. Heat-Set Inserts

**Six inserts** are required:

| Quantity | Thread | Diameter | Length | Purpose |
|---:|---|---:|---:|---|
| 2 | M2 | 3.5 mm | 3 mm | LCD mounting |
| 2 | M2.5 | 3.5 mm | 3 mm | Teensy retaining tabs |
| 2 | M3 | 4 mm | 4 mm | USB-A breakout mounting |

These insert sizes were chosen around hardware available during development, and the supplied STL pilot holes match them.

> **LCD limitation:** The display PCB mounting holes accommodate **M2 screws**. Do not force larger screws through the PCB.

The M2.5 inserts retain the Teensy tabs; the M3 inserts retain the USB-A breakout. Install inserts square to the surface with a suitable heated-insert tip and let the PETG cool before fastening.

### Using Different Inserts

The editable OpenSCAD source can be adjusted for different insert diameters, lengths and screw clearances. Depending on the substitution, also check boss diameter, hole depth and surrounding wall thickness. **Regenerate the affected STLs** after modifying the model. Do not force oversized inserts into the supplied parts.

## 5. Screws

| Quantity | Thread | Length | Purpose |
|---:|---|---|---|
| 2 | M2 | 5 mm | LCD mounting |
| 2 | M2.5 | 7 mm | Teensy retaining tabs |
| 2 | M3 | Length to suit mounting | USB-A breakout |

**Six screws** in total. The encoder uses its existing threaded collar and retaining nut.

Choose the M3 length to suit the breakout thickness and insert engagement. Screws must not bottom out, press against exposed electronics or overstress the PCB.

## 6. Magnets

The removable bottom cover uses **four attracting pairs**:

| Quantity | Magnet | Location |
|---:|---|---|
| 4 | Neodymium disc, 5 mm diameter × 1 mm thick | Bottom cover |
| 4 | Neodymium disc, 4 mm diameter × 2 mm thick | Main body |

**Eight magnets** in total. Test the polarity of every mating pair **before gluing**. Incorrect polarity will cause repulsion and prevent the cover seating properly.

## 7. Assembly Materials

- PETG-compatible adhesive for bonding the top panel to the body.
- Suitable adhesive for securing the magnets.
- Kapton tape to insulate exposed Teensy contacts beneath retaining tabs.
- Optional thin compressible foam to eliminate movement in the Teensy cradle.
- Optional heat-shrink tubing to protect soldered wiring connections.

Use adhesive sparingly near electronics and avoid permanently bonding serviceable components.

## 8. Enclosure Dimensions

| Property | V7 dimension |
|---|---:|
| Overall width | 85 mm |
| Overall depth | 75 mm |
| Front height | 20 mm |
| Rear height | 51 mm |
| Top slope | Approximately 22.5° |
| Outer corner radius | 4 mm |
| Top panel thickness | 3 mm |
| Main wall thickness | 2.5 mm |
| Bottom cover thickness | 2.5 mm |
| Exterior lid chamfer | 1 mm |
| LCD opening chamfer | 1 mm |
| Bottom alignment ridge height | 5 mm |
| Bottom alignment ridge thickness | 2 mm |

The Teensy end stop extends **4 mm** from the bottom-cover alignment ridge.

## 9. Assembly Instructions

### Step 1: Prepare the printed parts

Inspect all five parts and remove any printing artefacts. Check the fit of the bottom alignment ridge, LCD and encoder openings, USB connector openings, retaining tabs and magnet pockets.

### Step 2: Install heat-set inserts

Install the six inserts in their corresponding locations. Keep them perpendicular to the mounting surfaces, avoid overheating the PETG and let the plastic cool before inserting screws.

### Step 3: Mount the LCD

Position the DFRobot DFR0995 behind the opening in the top panel. Secure it using **two M2 × 5 mm screws** and the M2 inserts. Align the visible display area and avoid overtightening.

### Step 4: Mount the encoder

Pass the encoder shaft through the top panel and secure it using its threaded collar and nut. Confirm free rotation, push-button movement and rear wiring clearance.

### Step 5: Mount the USB-A breakout

Position the Core Electronics CE09241 on the bottom cover. Secure it with the two M3 screws and inserts. Check that the socket lines up with the rear opening and that a USB-A plug can be inserted and removed freely.

### Step 6: Mount the Teensy

Position the Teensy 4.1 in its bottom-cover cradle against the printed end stop and Micro-USB bridge. Insulate any exposed contacts that could touch the retaining tabs with Kapton tape. Fit the left and right tabs with **two M2.5 × 7 mm screws**. Optional thin foam can remove minor movement; do not overtighten.

### Step 7: Route wiring

Route the display, encoder and shielded USB Host wiring away from screw holes, moving parts, magnets and the bottom-cover mating surfaces. Avoid sharp bends at solder joints and provide slack to prevent strain on the Teensy's USB Host connections.

### Step 8: Fit the magnets

Dry-fit all four attracting pairs and confirm polarity. Glue the magnets into their corresponding pockets and allow the adhesive to cure. Verify the bottom cover aligns and retains correctly.

### Step 9: Test-fit the enclosure

Before permanently bonding the top panel, verify electronics clearance, wiring routing, USB plug access, LCD alignment, encoder operation and bottom-cover fit. Ensure no wires are pinched.

### Step 10: Bond the top panel

Align the angled top panel with the main body and bond it using PETG-compatible adhesive. Allow it to cure fully.

### Step 11: Final assembly

Attach the magnetic bottom cover. Confirm both rear USB connectors remain accessible, the LCD is visible, the encoder turns and clicks freely, and the cover can be removed for servicing.

## 10. Customising the Enclosure

Editable source: [`../source/Merc_USB_Adapter_Enclosure.scad`](../source/Merc_USB_Adapter_Enclosure.scad)

The OpenSCAD model can be adapted for alternative inserts, screws, mounting clearances, enclosure dimensions and print tolerances.

After editing the source:

1. Select the desired component using the model's part-selection controls.
2. Render it in OpenSCAD.
3. Export the part as STL.
4. Repeat for any affected components.
5. Check compatibility with the remaining parts before printing.

**If you only want to print the original design, use the supplied STLs and the documented mounting hardware.**

## 11. License

This enclosure is part of the **ZBoard-SteelSeries-Merc-USB-Adapter** project, distributed under **GNU GPL v3.0**. See the repository's [LICENSE](../../LICENSE) file for the full terms.

Community modifications and improvements are welcome.

# 03. Enclosure Assembly

This guide covers printing and assembling the **V7 enclosure** for the Merc USB Adapter. It assumes the electronics have already been soldered and tested using [02-ELECTRONICS-ASSEMBLY.md](02-ELECTRONICS-ASSEMBLY.md).

The enclosure consists of a glued angled top and main body, plus a removable magnetic bottom cover. The Teensy 4.1 and USB-A breakout mount to the bottom cover. The LCD and rotary encoder mount to the top.

> **Before starting:** Keep the USB adapter disconnected from the PC and Merc keyboard throughout mechanical assembly. Test-fit everything before gluing the top or magnets. Do not force the circuit boards or bend wires sharply.

![V7 enclosure printed parts](../images/Merc_adapter_printed_parts.jpg)

*The enclosure consists of three main printed components and two smaller Teensy retaining tabs.*

## 1. Parts and materials

### 3D-printed parts

Print **one of each** from the V7 OpenSCAD model:

1. Main enclosure body (`print_part = "body"`)
2. Angled top panel (`print_part = "top"`)
3. Removable bottom cover (`print_part = "bottom"`)
4. Left Teensy retaining tab (`print_part = "tab_left"`)
5. Right Teensy retaining tab (`print_part = "tab_right"`)

The top panel is exported **face down** for printing. The bottom cover includes the Teensy cradle, Micro-USB retaining bridge, 4 mm end stop, USB-A mounting posts, alignment ridge and magnet pockets.

### Fasteners and magnets

| Quantity | Item | Used for |
|---|---|---|
| 2 | M2 screws, 5 mm long | LCD |
| 2 | M2 heat-set inserts, 3.5 mm outside diameter × 3 mm long | LCD |
| 2 | M2.5 screws, 7 mm long | Teensy retaining tabs |
| 2 | M2.5 heat-set inserts, 3.5 mm outside diameter × 3 mm long | Retaining tabs |
| 2 | M3 screws, selected to suit the insert and PCB thickness | USB-A breakout |
| 2 | M3 heat-set inserts, 4 mm outside diameter × 4 mm long | USB-A breakout |
| 4 | Neodymium disc magnets, **5 × 1 mm** | Bottom cover |
| 4 | Neodymium disc magnets, **4 × 2 mm** | Main body |
| 1 | Encoder's original retaining nut | Rotary encoder |

*Heat-set inserts are small metal threaded fittings that are installed into plastic using controlled heat. They allow screws to be fitted and removed without damaging the printed plastic.*

### Other materials and tools

- PETG filament, preferably black to match the original design
- 3D printer and slicer (for example, OrcaSlicer)
- A small amount of **cyanoacrylate (CA, or superglue)** for the top-panel joint and magnets
- Soldering iron with an appropriate heat-set insert tip, or another controlled insert installation method
- Small screwdrivers, tweezers and optional needle-nose pliers
- Kapton tape to protect Teensy PCB contacts beneath retaining tabs
- Optional thin, compressible foam for a future adjustment to the Teensy end stop (not used in the current build)

> **Important:** The pilot holes in the model were designed around the inserts used for the prototype. Check your own inserts and test installation on a scrap print before fitting them to the enclosure.

## 2. Print the enclosure

1. Open the V7 `.scad` file in OpenSCAD.
2. Set `debug_mode = false`.
3. Select one `print_part` value at a time, press **F6**, and export its STL.
4. Import the five STLs into your slicer.
5. Confirm that the **top panel's exterior face is against the print bed**. The other parts may need orientation in the slicer.
6. Slice and inspect the layers, particularly around the LCD insert holes, Teensy bridge, magnet pockets and USB-A mounting posts.
7. Print the parts and allow them to cool before removal.

**PETG printing guidance:** Use the temperatures, cooling, speeds and other settings appropriate for your particular printer and PETG filament. The prototype was printed with **2 perimeters and 5% gyroid infill**; these are examples, not requirements.

| Setting | Starting point |
|---|---|
| Layer height | 0.20 mm |
| Perimeters/walls | 2 used for the prototype; adjust for your printer and desired strength |
| Infill | 5% gyroid used for the prototype; adjust as needed |
| Scale | 100% |
| Nozzle and bed temperatures | Use the PETG manufacturer's recommended range |
| Supports | Avoid where possible; check slicer preview for local overhangs |

The model uses approximately **85 × 75 mm** footprint, **20 mm front height**, **51 mm rear height**, **2.5 mm walls**, **3 mm top panel**, **2.5 mm bottom cover**, and **4 mm outer corner radius**. The bottom alignment ridge is **5 mm high**.

> **Do not glue anything yet.** First confirm that the top sits on the main body, the bottom ridge fits inside the body, and the USB openings are clear. A little resistance from PETG tolerances may be normal; forcing parts together can crack thin features.

## 3. Fit the heat-set inserts

1. Identify the two LCD insert pockets beneath the top panel, the two retaining-tab posts on the bottom cover, and the two USB-A mounting posts on the bottom cover.
2. Check each insert type against the corresponding pocket before heating it.
3. With the part supported on a stable, heat-resistant surface, gently heat-set each insert **straight into its pocket**, stopping flush with the mounting surface. Do not push through the opposite face.
4. Allow the plastic to cool completely before trying a screw.
5. Test each screw by hand. It should thread smoothly without forcing it or bottoming out.

> **Caution:** A hot insert can soften or deform nearby PETG. The LCD bosses have limited material around their insert pockets. Use controlled heat and pressure, and stop if the boss begins to deform.

## 4. Glue the top panel to the main body

The tested assembly order is to **glue the empty top panel to the main body first**, then install the LCD and encoder through the open bottom.

1. Dry-fit the top panel onto the main body and check that the front and side edges align.
2. Check that the locating lip fits and that the LCD and encoder openings are clear.
3. Apply a **small drop of cyanoacrylate (CA, or superglue)** to suitable mating areas. Keep adhesive away from the LCD opening, encoder hole and internal mounting features.
4. Seat the top panel and hold it aligned until the glue has set. Follow the adhesive's safety and curing instructions.
5. Leave the bottom open for fitting the electronics.

**Do not glue the magnetic bottom cover.**

## 5. Fit the LCD to the top panel

1. With the glued top and main body resting securely on a clean, soft cloth, access the LCD mounting area through the open bottom.
2. Position the **DFRobot DFR0995 1.47-inch LCD** behind its landscape opening. The active display should be centred and sit close to the bezel without pressure on the glass.
3. Align the two LCD mounting holes with the M2 inserts, spaced **40.5 mm** apart.
4. Fit the two **M2 × 5 mm screws**. Tighten gently and evenly. Do not overtighten or bend the PCB.
5. Check the front: the display should be flush or neatly recessed, with no visible obstruction or pressure on the glass.
6. Route its soldered wires toward the interior, without pulling on their joints.

## 6. Fit the rotary encoder

1. Through the open bottom, insert the **Core Electronics CE09436** encoder's threaded shaft through the hole to the right of the LCD.
2. Fit the encoder's original retaining nut from above and tighten it enough to stop rotation of the encoder housing. Do not overtighten against the printed panel.
3. Fit the existing knob to the approximately **6 mm shaft**.
4. Check that the knob rotates freely and can be pressed without rubbing the top panel.
5. Route the five encoder wires sideways into the enclosure, leaving a gentle bend.

![LCD and encoder installed, with internal wiring](../images/Merc_adapter_internal_mounted.jpg)

## 7. Fit the Teensy 4.1 to the bottom cover

1. Find the Teensy cradle on the **left side** of the removable bottom cover. The Micro-USB connector faces the rear opening.
2. Inspect the four support pads and side guides. Remove any printing debris or stringing.
3. Slide the Micro-USB end of the Teensy carefully beneath the fixed retaining bridge, then lower the opposite end onto the support pads.
4. Check that the underside solder joints are clear of the bottom cover. Do not force the board into the guides.
5. Fit a small piece of **Kapton tape** over any exposed PCB contacts that could touch the retaining tabs.
6. Position the left and right printed retaining tabs over the clear PCB edges at the end opposite Micro-USB.
7. Secure them with the **M2.5 × 7 mm screws**. Tighten gently until the board is retained without bending it.
8. Check the **4 mm end stop** at the front of the cradle. The PCB should have very little front-to-back movement. No foam was used in the current build; a thin foam pad may be considered during future refinement.
9. Confirm that the Micro-USB socket is unobstructed and the wires are not trapped under the bridge or tabs.

## 8. Fit the USB-A breakout

1. Locate the two M3 mounting posts on the **right rear** of the bottom cover.
2. Position the **Core Electronics CE09241 USB-A female breakout** with its socket facing the rear of the enclosure.
3. Align its two mounting holes, approximately **13 mm** apart, with the inserts.
4. Select M3 screws **no longer than the combined length of the insert (4 mm) and PCB thickness (approximately 2 mm)**, measured from beneath the screw head. This gives a **6 mm maximum** for this breakout, provided the screw head sits directly against the PCB. Check that the screws engage securely without bottoming out, then tighten gently. If using washers or different hardware, recheck the effective length.
5. Check that the metal USB-A socket sits approximately flush with the rear opening when the bottom cover is fitted.
6. Route the existing approximately **75 mm shielded USB Host cable** in a gentle curve between the breakout and Teensy. Avoid sharp bends and any tension on the soldered ends.

> **Important:** Do not shorten, desolder or rewire the working USB Host cable just to fit the enclosure. Check the cable path before closing the case.

## 9. Fit the magnets

The enclosure uses **four pairs of magnets**, with different sizes in each half:

- **Bottom cover:** Four 5 × 1 mm magnets.
- **Main body:** Four 4 × 2 mm magnets.

1. Dry-fit each magnet in its pocket. It should sit flat without excessive force.
2. Mark the orientation of the magnets so every opposing pair will **attract**, not repel.
3. Secure the four 5 × 1 mm magnets in the bottom cover pockets using a small drop of cyanoacrylate (superglue).
4. Secure the four 4 × 2 mm magnets in the matching main-body pockets using a small drop of cyanoacrylate.
5. Let the adhesive cure fully before bringing the halves together.
6. Test the bottom cover: the **5 mm alignment ridge** should enter the body smoothly, and the magnets should hold the cover closed.

> **Tip:** Test polarity twice before applying glue. A magnet installed backwards is difficult to remove cleanly.

## 10. Close and inspect the enclosure

1. Arrange the LCD and encoder wires inside the main body. Avoid sharp bends, pinched insulation and pressure on solder joints.
2. Bring the bottom cover, with the Teensy and USB-A breakout attached, up to the main body.
3. Guide the two USB sockets into their rear openings and engage the alignment ridge.
4. Allow the magnets to pull the cover into place. Do not force it if a wire or component is obstructing the fit.
5. Check the seam around the enclosure. The bottom should sit evenly without a visible gap caused by trapped wiring.
6. Insert and remove the Micro-USB and Merc USB-A plugs carefully. Check that neither PCB moves or pulls on its soldered connections.
7. Check that the LCD is visible and the encoder knob turns and presses freely.
8. Finally, connect the adapter to the PC and Merc keyboard and confirm the previously tested keyboard, display and encoder functions still work.

![Rear USB connections](../images/Merc_adapter_rear.jpg)

![Finished enclosure](../images/Merc_adapter_finished.jpg)

## 11. If something does not fit

- **Bottom cover will not close:** Check the ridge, magnet support reliefs, cable routing and whether the USB sockets are aligned.
- **Teensy moves during USB insertion:** Check retaining tabs and the 4 mm end stop. Optional foam is a future refinement, not part of the current build.
- **LCD does not sit correctly:** Check the D-shaped mounting bosses, insert positions and screw length. Never force the display against the bezel.
- **USB-A socket does not align:** Recheck the breakout's orientation and mounting post fit.
- **Magnets do not hold:** Check polarity, seating and adhesive cure. Do not rely on magnets alone to absorb USB insertion forces.

The OpenSCAD source is parametric, so dimensions can be adjusted for printer tolerances. Preserve a known-good copy before modifying the model.

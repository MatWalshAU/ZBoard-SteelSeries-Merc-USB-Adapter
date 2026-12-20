// ZBoard / SteelSeries Merc USB Adapter | Enclosure V7
// Parametric three-piece FDM enclosure for Teensy 4.1, DFR0995 LCD,
// rotary encoder and CE09241 USB-A breakout.
//
// Units: millimetres. Positive Y points toward the rear USB openings.
// Main body and bottom cover share Z=0; bottom plate extends below it.
// Lid is modelled flat for STL export, then rotated for assembly preview.
//
// This is a source cleanup of the tested design, not a redesign.
// Validate F6 renders and compare exported STLs before replacing V7.

$fn = 64;

// ---- Enclosure envelope ----
width = 85;
depth = 75;
front_height = 20;
rear_height = 51;
wall = 2.5;
top_thickness = 3;
bottom_thickness = 2.5;
corner_radius = 4;

// ---- Bottom-cover registration ----
ridge_height = 5;
ridge_thickness = 2;
ridge_clearance = 0.3;

// ---- Magnetic bottom retention ----
// Bottom: 5 x 1 mm magnets; body: 4 x 2 mm magnets.
// Pocket diameters include provisional glue/printing clearance.
bottom_magnet_d = 5.3;
bottom_magnet_depth = 1.2;
top_magnet_d = 4.3;
top_magnet_depth = 2.2;
magnet_boss_d = 7;
magnet_offset = 10;
magnet_boss_h = 7.5;

// ---- DFRobot DFR0995 display and encoder ----
lcd_x = 34;
lcd_y = 38;
lcd_open_width = 32.35;
lcd_open_height = 17.39;
lcd_corner_radius = 2;
lcd_boss_flat_offset = 1.5; // User-adjusted LCD boss clearance
encoder_x = 68;
encoder_y = 38;
encoder_hole_diameter = 7.4;
lid_chamfer = 1.0;
lcd_chamfer = 1.0;

// ---- Rear USB openings ----
micro_x = 22;
micro_notch_width = 14;
micro_notch_height = 9;
usb_a_x = 62;
usb_a_notch_width = 19;
usb_a_notch_height = 17;

// ---- Teensy 4.1 PCB cradle ----
teensy_length = 60.96;
teensy_width = 17.78;
teensy_x = 22;
teensy_y = 41;
teensy_clearance = 0.6;
teensy_support_height = 3;
teensy_guide_height = 2;

// ---- Teensy retaining tabs, M2.5 screws and inserts ----
teensy_retainer_offset = 10;
retainer_post_diameter = 7;
retainer_post_height = 5;
retainer_insert_diameter = 3.3;
retainer_insert_depth = 3.2;
retainer_tab_thickness = 2;
retainer_screw_clearance = 2.8;

// ---- USB-A breakout posts, M3 inserts ----
usb_mount_spacing = 13;
usb_mount_y = depth - 16.5;
usb_post_height = 6;
usb_post_diameter = 8;
usb_insert_diameter = 3.8;
usb_insert_depth = 4.2;

// ---- Preview / STL export ----
// print_part: "all", "body", "top", "bottom", "tab_left", "tab_right"
// view_mode affects only print_part="all".
// Set debug_mode=true to show only the lid/body interference intersection.
view_mode = "exploded";
print_part = "all";
debug_mode = false;

// ---- Derived geometry ----
slope = (rear_height - front_height) / depth;
angle = atan(slope);
lid_z_offset = front_height - top_thickness / cos(angle);
magnet_positions = [
    [magnet_offset, magnet_offset],
    [width - magnet_offset, magnet_offset],
    [magnet_offset, depth - magnet_offset],
    [width - magnet_offset, depth - magnet_offset]
];

// ====================================================================
// GEOMETRY UTILITIES
// ====================================================================
// Hulled wedge avoids invalid polyhedron faces in earlier prototypes.
module wedge(x0,x1,y0,y1,z0,front_z,s) {
    hull() {
        translate([x0,y0,z0])
            cube([x1-x0,0.01,front_z+s*y0-z0]);
        translate([x0,y1-0.01,z0])
            cube([x1-x0,0.01,front_z+s*y1-z0]);
    }
}

module rounded_window(w,h,r) {
    offset(r=r) square([w-2*r,h-2*r],center=true);
}

module rounded_boundary(height) {

    translate([
        width / 2,
        depth / 2,
        0
    ])

    linear_extrude(height = height)

        offset(r = corner_radius)

            square([
                width - 2 * corner_radius,
                depth - 2 * corner_radius
            ], center = true);
}


// ====================================================================
// MAIN BODY AND MAGNET HOLDERS
// ====================================================================
module rear_notches() {
    translate([micro_x-micro_notch_width/2,depth-wall-0.5,-0.1])
        cube([micro_notch_width,wall+2,micro_notch_height+0.1]);
    translate([usb_a_x-usb_a_notch_width/2,depth-wall-0.5,-0.1])
        cube([usb_a_notch_width,wall+2,usb_a_notch_height+0.1]);
}

module magnet_bosses() {
    for (p=magnet_positions) {
        translate([p[0],p[1],0])
            cylinder(d=magnet_boss_d,h=magnet_boss_h);
        if (p[0]<width/2)
            translate([wall-0.3,p[1]-2,0])
                cube([p[0]-wall+0.3,4,magnet_boss_h]);
        else
            translate([p[0],p[1]-2,0])
                cube([width-wall-p[0]+0.3,4,magnet_boss_h]);
    }
}

module main_body_unrounded() {
    difference() {
        union() {
            // Open at BOTH ends: hollow angled walls, no roof.
            difference() {
                wedge(
                    0, width,
                    0, depth,
                    0,
                    front_height - top_thickness/cos(angle),
                    slope
                );
                wedge(wall,width-wall,wall,depth-wall,-0.1,
                      front_height+1,slope);
            }
            magnet_bosses();
        }
        rear_notches();
        // Magnet pockets face the removable bottom cover.
        for (p=magnet_positions)
            translate([p[0],p[1],-0.1])
                cylinder(d=top_magnet_d,h=top_magnet_depth+0.1);
    }
}

// Round the outside only; retain the original internal mounting geometry.
module main_body() {

    intersection() {

        main_body_unrounded();

        rounded_boundary(rear_height + 5);
    }
}


// ====================================================================
// LCD MOUNTS AND ANGLED SOURCE GEOMETRY
// ====================================================================
// D-shaped bosses clear the display glass. Preserve user-tuned 1.5 mm flat offset.
module lcd_mount_bosses() {

    lcd_hole_spacing = 40.5;

    lcd_boss_diameter = 7;
    lcd_boss_height = 1.8;

    lcd_insert_diameter = 3.3;
    lcd_insert_depth = 3.2;

    // Convert LCD position to the angled panel coordinates
    lcd_local_y = lcd_y / cos(angle);

    translate([
        0,
        0,
        front_height - top_thickness/cos(angle)
    ])

    rotate([angle, 0, 0]) {

        for (x = [
            lcd_x - lcd_hole_spacing/2,
            lcd_x + lcd_hole_spacing/2
        ]) {

            translate([x, lcd_local_y, 0])

            difference() {

                // D-shaped mounting boss
                intersection() {

                    // Original cylindrical boss
                    translate([0, 0, -lcd_boss_height])
                        cylinder(
                            h = lcd_boss_height + 0.2,
                            d = lcd_boss_diameter
                        );

                    // Remove material facing the LCD
                    if (x < lcd_x) {

                        // Left boss: flatten right side
                        translate([
                            -10,
                            -10,
                            -lcd_boss_height - 0.1
                        ])
                            cube([
                                10 + lcd_boss_flat_offset,
                                20,
                                lcd_boss_height + 0.4
                            ]);

                    } else {

                        // Right boss: flatten left side
                        translate([
                            -lcd_boss_flat_offset,
                            -10,
                            -lcd_boss_height - 0.1
                        ])
                            cube([
                                10 + lcd_boss_flat_offset,
                                20,
                                lcd_boss_height + 0.4
                            ]);
                    }
                }

                // Existing M2 insert pocket
                translate([
                    0,
                    0,
                    -lcd_boss_height - 0.1
                ])
                    cylinder(
                        h = lcd_insert_depth + 0.1,
                        d = lcd_insert_diameter
                    );
            }
        }
    }
}

// Blind M2 insert pockets extend from bosses into the lid.
module lcd_insert_cutouts() {

    lcd_hole_spacing = 40.5;
    lcd_insert_diameter = 3.3;
    lcd_insert_depth = 3.2;
    lcd_boss_height = 1.8;

    lcd_local_y = lcd_y / cos(angle);

    translate([
        0,
        0,
        front_height - top_thickness/cos(angle)
    ])

    rotate([angle, 0, 0]) {

        for (x = [
            lcd_x - lcd_hole_spacing/2,
            lcd_x + lcd_hole_spacing/2
        ]) {

            translate([
                x,
                lcd_local_y,
                -lcd_boss_height - 0.1
            ])

            cylinder(
                h = lcd_insert_depth + 0.1,
                d = lcd_insert_diameter
            );
        }
    }
}

// Angled source geometry retains the verified LCD/encoder and underside lip positions.
module top_panel_unrounded() {
    difference() {
        union() {
            // Panel's upper face is at front_height + slope*y.
            translate([0,0,front_height-top_thickness/cos(angle)])
                rotate([angle,0,0])
                    cube([
                    width,
                    depth/cos(angle) + top_thickness*tan(angle) + 1,
                    top_thickness
                ]);

            // Locating lips on underside, set inside the body walls.
            // Segments follow the same slope as the panel.
            translate([0,0,front_height-top_thickness/cos(angle)])
                rotate([angle,0,0]) {
                    lip_inset=wall+2.5;
                    lip_height=3;
                    lip_width=1.5;
                    translate([lip_inset,lip_inset,-lip_height])
                        cube([lip_width,depth/cos(angle)-2*lip_inset,lip_height+0.1]);
                    translate([width-lip_inset-lip_width,lip_inset,-lip_height])
                        cube([lip_width,depth/cos(angle)-2*lip_inset,lip_height+0.1]);
                    translate([lip_inset,lip_inset,-lip_height])
                        cube([width-2*lip_inset,lip_width,lip_height+0.1]);
                    translate([lip_inset,depth/cos(angle)-lip_inset-lip_width,-lip_height])
                        cube([width-2*lip_inset,lip_width,lip_height+0.1]);
                }
            lcd_mount_bosses();
        }
        // Openings perpendicular to the angled top face.
        translate([lcd_x,lcd_y,front_height+slope*lcd_y])
            rotate([angle,0,0])
                translate([0,0,-12])
                    linear_extrude(height=24)
                        rounded_window(lcd_open_width,lcd_open_height,lcd_corner_radius);
        translate([encoder_x,encoder_y,front_height+slope*encoder_y])
            rotate([angle,0,0])
                translate([0,0,-12])
                    cylinder(d=encoder_hole_diameter,h=24);
        // Extend M2 insert pockets into the top panel
        lcd_insert_cutouts();
    }
}


// ====================================================================
// FLAT LID AND CHAMFERS
// ====================================================================
// Flat-coordinate rounded footprint for lid export.
module flat_lid_boundary() {

    local_depth = depth / cos(angle);

    translate([
        width / 2,
        local_depth / 2,
        -20
    ])

    linear_extrude(height = 35)

    offset(r = corner_radius)

    square([
        width - 2 * corner_radius,
        local_depth - 2 * corner_radius
    ], center = true);
}

module flat_lcd_chamfer_cut() {

    eps = 0.02;

    // LCD position in flat lid coordinates
    // Account for the panel thickness when reversing its rotation
    lcd_local_y =
        lcd_y / cos(angle)
        + top_thickness * tan(angle);

    translate([
        lcd_x,
        lcd_local_y,
        top_thickness - lcd_chamfer
    ])

    hull() {

        // Original LCD opening at chamfer bottom
        linear_extrude(height = eps)
            rounded_window(
                lcd_open_width,
                lcd_open_height,
                lcd_corner_radius
            );

        // Enlarged opening at upper surface
        translate([0, 0, lcd_chamfer])
            linear_extrude(height = eps)
                rounded_window(
                    lcd_open_width + 2*lcd_chamfer,
                    lcd_open_height + 2*lcd_chamfer,
                    lcd_corner_radius + lcd_chamfer
                );
    }
}

// Compensate front edge through lid thickness so it becomes vertical in assembly.
module lid_profile(z_height) {

    local_depth = depth / cos(angle);

    // Front edge compensation
    front_offset = z_height * tan(angle);

    translate([
        width / 2,
        (local_depth + front_offset) / 2
    ])

    offset(r = corner_radius)

        square([
            width - 2 * corner_radius,
            local_depth - front_offset
                - 2 * corner_radius
        ], center = true);
}

// Front profile solid; used as actual geometric boundary, not a preview.
module front_profile_solid() {

    hull() {

        // Lower outline
        linear_extrude(height = 0.01)
            lid_profile(0);

        // Upper outline
        translate([0, 0, top_thickness])
            linear_extrude(height = 0.01)
                lid_profile(top_thickness);
    }
}

// Single continuous 1 mm bevel follows the corrected front profile.
module lid_chamfer_cut() {

    eps = 0.02;

    difference() {

        // Cutting volume covering the upper perimeter
        translate([
            -2,
            -2,
            top_thickness - lid_chamfer
        ])
            cube([
                width + 4,
                depth/cos(angle) + 4,
                lid_chamfer + 2*eps
            ]);

        // Tapered boundary following corrected V7 profile
        hull() {

            // Full profile at bottom of chamfer
            translate([
                0,
                0,
                top_thickness - lid_chamfer
            ])
                linear_extrude(height = eps)
                    lid_profile(
                        top_thickness - lid_chamfer
                    );

            // Inset profile at upper surface
            translate([
                0,
                0,
                top_thickness
            ])
                linear_extrude(height = eps)
                    offset(delta = -lid_chamfer)
                        lid_profile(top_thickness);
        }
    }
}

// Final printable lid. Preserve this Boolean sequence.
module flat_top_panel() {

    difference() {

        intersection() {

            // Original lid before exterior chamfering
            rotate([-angle, 0, 0])
                translate([0, 0, -lid_z_offset])
                    top_panel_unrounded();

            // Preserve the rounded external boundary
            flat_lid_boundary();

            // Corrected front profile
            union() {

                front_profile_solid();

                // Preserve underside mounting features
                translate([-5, -5, -30])
                    cube([
                        width + 10,
                        depth/cos(angle) + 10,
                        30
                    ]);
            }
        }

        // Continuous chamfer following geometry
        lid_chamfer_cut();

        // Preserve the working 1 mm LCD chamfer
        flat_lcd_chamfer_cut();
    }
}

// Assembly-only rotation; top STL remains flat.
module assembled_lid() {

    translate([0, 0, lid_z_offset])
        rotate([angle, 0, 0])
            flat_top_panel();
}


// ====================================================================
// BOTTOM COVER AND ELECTRONICS MOUNTS
// ====================================================================
// 5 mm cover registration with reliefs for USB openings and magnet supports.
module alignment_ridge() {
    difference() {
        translate([wall+ridge_clearance,wall+ridge_clearance,0])
            difference() {
                cube([width-2*(wall+ridge_clearance),
                      depth-2*(wall+ridge_clearance),ridge_height]);
                translate([ridge_thickness,ridge_thickness,-0.1])
                    cube([width-2*(wall+ridge_clearance+ridge_thickness),
                          depth-2*(wall+ridge_clearance+ridge_thickness),
                          ridge_height+0.2]);
            }
        // Rear USB interruptions in ridge.
        translate([micro_x-micro_notch_width/2,depth-10,-0.1])
            cube([micro_notch_width,12,ridge_height+0.2]);
        translate([usb_a_x-usb_a_notch_width/2,depth-10,-0.1])
            cube([usb_a_notch_width,12,ridge_height+0.2]);
        // Clearance notches for wall-connected magnet bosses/supports.
        for (p=magnet_positions) {
            if (p[0]<width/2)
                translate([-0.1,p[1]-4.6,-0.1])
                    cube([p[0]+5,9.2,ridge_height+0.2]);
            else
                translate([p[0]-5,p[1]-4.6,-0.1])
                    cube([width-p[0]+5.1,9.2,ridge_height+0.2]);
        }
    }
}

// Raised PCB supports, plus asymmetric guides to clear rear-left magnet boss.
module teensy_cradle() {

    board_left = teensy_x - teensy_width/2;
    board_front = teensy_y - teensy_length/2;

    // Four small PCB support pads
    for (x = [
        board_left + 5,
        board_left + teensy_width - 5
    ]) {

        for (y = [
            board_front + 12,
            board_front + teensy_length - 8
        ]) {

            translate([
                x - 2,
                y - 2,
                0
            ])

            cube([
                4,
                4,
                teensy_support_height
            ]);
        }
    }

    // Left PCB guide
    translate([
        board_left - teensy_clearance - 1.5,
        board_front + 12,
        0
    ])

    cube([
        1.5,
        teensy_length - 24,
        teensy_support_height + teensy_guide_height
    ]);

    // Right PCB guide
    translate([
        board_left + teensy_width + teensy_clearance,
        board_front + 12,
        0
    ])

    cube([
        1.5,
        teensy_length - 20,
        teensy_support_height + teensy_guide_height
    ]);
}

// Two M3 insert posts for breakout; PCB remains on removable bottom.
module usb_a_mounts() {

    for (x = [
        usb_a_x - usb_mount_spacing/2,
        usb_a_x + usb_mount_spacing/2
    ]) {

        translate([x, usb_mount_y, 0])

        difference() {

            // Mounting post
            cylinder(
                h = usb_post_height,
                d = usb_post_diameter
            );

            // Heat-set insert pilot hole
            translate([
                0,
                0,
                usb_post_height - usb_insert_depth
            ])

            cylinder(
                h = usb_insert_depth + 0.1,
                d = usb_insert_diameter
            );
        }
    }
}

module teensy_retainer_posts() {

    board_left = teensy_x - teensy_width/2;
    board_right = teensy_x + teensy_width/2;

    board_front = teensy_y - teensy_length/2;

    retainer_y =
        board_front + teensy_retainer_offset;

    for (x = [
        board_left - 5.5,
        board_right + 5.5
    ]) {

        translate([x, retainer_y, 0])

        difference() {

            cylinder(
                h = retainer_post_height,
                d = retainer_post_diameter
            );

            translate([
                0,
                0,
                retainer_post_height
                    - retainer_insert_depth
            ])

            cylinder(
                h = retainer_insert_depth + 0.1,
                d = retainer_insert_diameter
            );
        }
    }
}

module teensy_retaining_tab(side = "left") {

    board_left = teensy_x - teensy_width/2;
    board_right = teensy_x + teensy_width/2;

    screw_x =
        side == "left"
        ? board_left - 5.5
        : board_right + 5.5;

    tip_x =
        side == "left"
        ? board_left - 0.5
        : board_right + 0.5;

    difference() {

        linear_extrude(
            height = retainer_tab_thickness
        )

        hull() {

            translate([screw_x, 0])
                circle(d = 6);

            translate([tip_x, 0])
                circle(d = 3);
        }

        translate([
            screw_x,
            0,
            -0.1
        ])

        cylinder(
            h = retainer_tab_thickness + 0.2,
            d = retainer_screw_clearance
        );
    }
}

// Captures Micro-USB end without loading the connector; avoid changing without fit test.
module teensy_usb_bridge() {

    board_left = teensy_x - teensy_width/2;
    board_right = teensy_x + teensy_width/2;
    board_rear = teensy_y + teensy_length/2;

    // Bridge dimensions
    bridge_post_width = 3;
    bridge_depth = 2;
    bridge_thickness = 2;

    // PCB support + PCB + USB housing + clearance
    bridge_clearance_height = 8.5;

    // Position just before the rear PCB edge
    bridge_y = board_rear - 2.5;

    // Supports outside the PCB edges
    left_x = board_left - bridge_post_width - 0.3;
    right_x = board_right + 1;

    union() {

        // Left support
        translate([
            left_x,
            bridge_y,
            0
        ])
        cube([
            bridge_post_width,
            bridge_depth,
            bridge_clearance_height
        ]);

        // Right support
        translate([
            right_x,
            bridge_y,
            0
        ])
        cube([
            bridge_post_width,
            bridge_depth,
            bridge_clearance_height
        ]);

        // Horizontal retaining bridge
        translate([
            left_x,
            bridge_y,
            bridge_clearance_height
        ])
        cube([
            right_x - left_x + bridge_post_width,
            bridge_depth,
            bridge_thickness
        ]);
    }
}

// 4 mm extension from front ridge; optional foam absorbs remaining PCB play.
module teensy_end_stop() {

    board_front = teensy_y - teensy_length/2;

    stop_width = 8;
    stop_height = 5;
    stop_clearance = 0.3;

    // Inside edge of front alignment ridge
    ridge_inner_y =
        wall + ridge_clearance + ridge_thickness;

    // Stop finishes just before the PCB edge
    stop_end_y = ridge_inner_y + 4;

    translate([
        teensy_x - stop_width/2,
        ridge_inner_y - 0.2,
        0
    ])

    cube([
        stop_width,
        stop_end_y - ridge_inner_y + 0.2,
        stop_height
    ]);
}

module bottom_cover_unrounded() {
    difference() {
        union() {
            translate([0,0,-bottom_thickness])
                cube([width,depth,bottom_thickness]);
            alignment_ridge();
            teensy_cradle();
            usb_a_mounts();
            teensy_retainer_posts();
            teensy_usb_bridge();
            teensy_end_stop();
        }
        // Magnet pockets open upwards, towards matching body magnets.
        for (p=magnet_positions)
            translate([p[0],p[1],-bottom_magnet_depth])
                cylinder(
                    d=bottom_magnet_d,
                    h=bottom_magnet_depth+0.1
                );
    }
}

// Match the rounded external footprint of the body.
module bottom_cover() {

    intersection() {

        bottom_cover_unrounded();

        translate([0, 0, -bottom_thickness])
            rounded_boundary(
                bottom_thickness + ridge_height + 5
            );
    }
}

// ====================================================================
// DISPLAY, EXPORT AND INTERFERENCE CHECK
// ====================================================================
// For STL export select one part, press F6, then export STL.
// The assembled/exploded views are for inspection, not STL export.
if (!debug_mode) {
    if (print_part == "body") {
        main_body();
    } else if (print_part == "top") {
        // Export lid face-down for FDM printing
        translate([0, depth / cos(angle), top_thickness])
            rotate([180, 0, 0])
                flat_top_panel();
    } else if (print_part == "bottom") {
        bottom_cover();
    } else if (print_part == "tab_left") {
        teensy_retaining_tab("left");
    } else if (print_part == "tab_right") {
        teensy_retaining_tab("right");
    } else if (print_part == "all") {
        if (view_mode == "assembled") {
            color("#35383e") main_body();
            color("#575c65") assembled_lid();
            color("#777b82") bottom_cover();
        } else {
            color("#35383e") main_body();
            translate([0, 0, 65])
                color("#575c65") assembled_lid();
            translate([width + 15, 0, bottom_thickness])
                color("#777b82") bottom_cover();
            translate([width + 20, depth + 15, 0])
                color("orange") teensy_retaining_tab("left");
            translate([width + 40, depth + 15, 0])
                color("orange") teensy_retaining_tab("right");
        }
    }
} else {
    // Raise lid 0.05 mm to exclude coincident mating faces from F6 test.
    color("red") intersection() {
        main_body();
        translate([0, 0, 0.05]) assembled_lid();
    }
}

#pragma once

#include "ProfileManager.h"

// ============================================================
// SteelSeries Merc USB Adapter
// Custom Profile Configuration
// Firmware v1.2
// ============================================================
//
// Default is a protected profile at index 0.
// It preserves the original Merc keyboard mappings.
//
// Custom profiles inherit all Default mappings unless an
// override is explicitly defined.
//
// Profiles are configured before compilation.
// Changes require recompiling and uploading the firmware.
//
// See PROFILE_FORMAT.md for mapping instructions and examples.
//
// ============================================================


// ------------------------------------------------------------
// Custom Mapping Definitions
// ------------------------------------------------------------
//
// No custom mappings are enabled in the release configuration.
//
// Example override:
//
// static const ProfileOverride fpsOverrides[] = {
//   {0x0C, 0x0223, 0x52, 0x00} // Gaming W -> Up Arrow
// };
//
// To enable an override, define its mapping table above the
// profile list and reference it in the appropriate profile.
//
// See PROFILE_FORMAT.md for the complete HID mapping reference.


// ------------------------------------------------------------
// Custom Profile List
// ------------------------------------------------------------
//
// Profile format:
//
// {"Profile Name", mappingTable, mappingCount}
//
// Use nullptr and 0 for profiles without custom mappings.
//
// Profile names must not exceed 14 characters.
// Add or remove profiles as required.
// The LCD profile menu supports scrolling.

static const ProfileDefinition customProfiles[] = {
  {"FPS Gaming", nullptr, 0},
  {"MMORPG",    nullptr, 0},
  {"Strategy",  nullptr, 0},
  {"Racing",    nullptr, 0}
};


// ------------------------------------------------------------
// Profile Count
// ------------------------------------------------------------
//
// Automatically calculates the number of custom profiles.
// Do not include Default in this count.

static constexpr size_t CUSTOM_PROFILE_COUNT =
    sizeof(customProfiles) / sizeof(customProfiles[0]);
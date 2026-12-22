#pragma once
#include <Arduino.h>

// Default mappings copied unchanged from verified v1.2.
// Consumer mappings are immutable; runtime state is kept in the main sketch.

// ============================================================
// GAMING KEYBOARD MAPPING
// The Merc uses separate Keyboard and Consumer Control HID collections.
// Their inputs are combined into deduplicated Windows keyboard reports.
// ============================================================

struct KeyMapping {
  uint8_t input;
  uint8_t output;
  uint8_t modifier;
  const char *name;
};

const KeyMapping gamingKeys[] = {

  // Gaming number row
  {0x59, 0x1E, 0, "G_1"},
  {0x5A, 0x1F, 0, "G_2"},
  {0x5B, 0x20, 0, "G_3"},
  {0x5C, 0x21, 0, "G_4"},
  {0x5D, 0x22, 0, "G_5"},
  {0x5E, 0x23, 0, "G_6"},
  {0x5F, 0x24, 0, "G_7"},
  {0x60, 0x25, 0, "G_8"},
  {0x61, 0x26, 0, "G_9"},
  {0x62, 0x27, 0, "G_10"},
  {0x57, 0x2D, 0, "G_11"},

  // Special gaming keys
  {0x76, 0x76, 0, "G_Q_LOAD"},
  {0x46, 0x46, 0, "G_PRT_SCR"},
  {0x79, 0x79, 0, "G_Q_SAVE"},
  {0x77, 0x39, 0, "G_CAPS"},

  // Gaming modifiers
  {0x54, 0, MOD_LSHIFT, "G_L_SHIFT"},
  {0x63, 0, MOD_LCTRL,  "G_L_CTRL"},

  // Gaming letters
  {0x6B, 0x17, 0, "G_T"},
  {0x67, 0x09, 0, "G_F"},
  {0x6C, 0x0A, 0, "G_G"},
  {0x6D, 0x19, 0, "G_V"},
  {0x6E, 0x05, 0, "G_B"},
  {0x74, 0x13, 0, "G_P"},
  {0x6F, 0x06, 0, "G_C"},

  // Space
  {0x55, 0x2C, 0, "G_SPACE"}
};

constexpr size_t GAMING_KEY_COUNT =
  sizeof(gamingKeys) / sizeof(gamingKeys[0]);


// ============================================================
// CONSUMER CONTROL GAMING MAPPING
// ============================================================

struct ConsumerMapping {
  uint16_t input;
  uint8_t output;
  uint8_t modifier;
  const char *name;
};

// Immutable default mapping data. Press/release state is stored in the sketch.
const ConsumerMapping consumerKeys[] = {


  {0x0227, 0x14, 0, "G_Q"},
  {0x0223, 0x1A, 0, "G_W"},
  {0x0221, 0x08, 0, "G_E"},
  {0x0224, 0x04, 0, "G_A"},
  {0x0226, 0x16, 0, "G_S"},
  {0x0225, 0x07, 0, "G_D"},
  {0x022A, 0x15, 0, "G_R"},
  {0x0192, 0x2B, 0, "G_TAB"},
  {0x018A, 0, MOD_LALT, "G_L_ALT"},

  // Merc keypad * / Local Machine Browser
  {0x0194, 0, 0, "K_NUMPAD_STAR"}
};
constexpr size_t CONSUMER_COUNT =
  sizeof(consumerKeys) / sizeof(consumerKeys[0]);


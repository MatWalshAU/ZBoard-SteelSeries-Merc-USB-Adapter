#include <Arduino.h>
#include <USBHost_t36.h>
#include <string.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// ============================================================
// SERIAL DEBUG CONFIGURATION
// ============================================================

// true  = detailed keyboard diagnostics
// false = normal operation with reduced logging

constexpr bool DEBUG_KEYS = false;

// ============================================================
// LCD CONFIGURATION
// ============================================================

constexpr uint8_t TFT_CS  = 10;
constexpr uint8_t TFT_DC  = 8;
constexpr uint8_t TFT_RST = 9;
constexpr uint8_t TFT_BL  = 7;

Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);

// ============================================================
// LCD CONNECTION STATUS
// ============================================================

bool mercConnected = false;
bool displayedConnectionState = false;
bool displayStatusInitialized = false;

// ============================================================
// ROTARY ENCODER CONFIGURATION
// ============================================================

constexpr uint8_t ENC_S1  = 2;
constexpr uint8_t ENC_S2  = 3;
constexpr uint8_t ENC_KEY = 4;

int lastEncoderS1 = HIGH;

bool encoderButtonRaw = HIGH;
bool encoderButtonStable = HIGH;

uint32_t encoderButtonChangedAt = 0;

constexpr uint32_t ENCODER_DEBOUNCE_MS = 20;

// ============================================================
// MERC ADAPTER LCD + ENCODER v1.0
// Teensy 4.1
//
// Merc VID: 0x1038
// Merc PID: 0x0210
//
// USB Type:
// Serial + Keyboard + Mouse + Joystick
//
// Features:
// - Regular keyboard passthrough
// - All 34 gaming-pad mappings
// - Gaming modifiers
// - Consumer Control translation
// - Original keypad * function
// - Num Lock-dependent numeric keypad
// - Windows LED state tracking
// - Held-key mapping preservation
// - Combined output state
// - Six-key rollover
// - ErrorRollOver protection
// - USB disconnect handling
// - Serial diagnostics
// - Seven media controls with release tracking
// - LCD connection status and rotary encoder input
// ============================================================

// ============================================================
// WINDOWS KEYBOARD LED STATE
// ============================================================

extern "C" volatile uint8_t keyboard_leds;

bool numLockOn = false;
uint8_t previousLEDs = 0xFF;

// ============================================================
// USB HOST
// ============================================================

USBHost myusb;

USBHub hub1(myusb);
USBHub hub2(myusb);

USBHIDParser hid1(myusb);
USBHIDParser hid2(myusb);
USBHIDParser hid3(myusb);
USBHIDParser hid4(myusb);

// ============================================================
// CONSTANTS
// ============================================================

constexpr uint8_t MAX_KEYS = 6;

constexpr uint8_t MOD_LCTRL  = 0x01;
constexpr uint8_t MOD_LSHIFT = 0x02;
constexpr uint8_t MOD_LALT   = 0x04;

constexpr uint16_t MERC_VID = 0x1038;
constexpr uint16_t MERC_PID = 0x0210;

constexpr uint16_t STAR_CONSUMER_USAGE = 0x0194;
constexpr uint16_t STAR_MEDIA_CODE = 0xE594;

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
// NUMERIC KEYPAD MAPPING
//
// Input is the original Merc keyboard usage.
// Output is the standard USB numeric keypad usage.
//
// These mappings apply only when Num Lock is ON.
// ============================================================

struct KeypadMapping {
  uint8_t input;
  uint8_t output;
  const char *name;
};

const KeypadMapping keypadKeys[] = {

  {0x78, 0x54, "KP_SLASH"},
  {0x7E, 0x5F, "KP_7"},
  {0x4A, 0x60, "KP_8"},
  {0x4B, 0x61, "KP_9"},

  // * is handled separately as Consumer Control 0x0194

  {0x49, 0x5C, "KP_4"},
  {0x4D, 0x5D, "KP_5"},
  {0x4E, 0x5E, "KP_6"},

  {0x56, 0x56, "KP_MINUS"},

  {0x4C, 0x59, "KP_1"},
  {0x7B, 0x5A, "KP_2"},
  {0x7C, 0x5B, "KP_3"},

  {0x7D, 0x57, "KP_PLUS"},
  {0x75, 0x62, "KP_0"},
  {0x7A, 0x63, "KP_DECIMAL"}
};

constexpr size_t KEYPAD_COUNT =
  sizeof(keypadKeys) / sizeof(keypadKeys[0]);

// ============================================================
// CONSUMER CONTROL GAMING MAPPING
// ============================================================

struct ConsumerMapping {
  uint16_t input;
  uint8_t output;
  uint8_t modifier;
  const char *name;
  bool pressed;

  // Output selected at keydown.
  // Remains unchanged until keyup.
  uint8_t activeOutput;
  uint8_t activeModifier;
};

ConsumerMapping consumerKeys[] = {

  {0x0227, 0x14, 0, "G_Q", false, 0, 0},
  {0x0223, 0x1A, 0, "G_W", false, 0, 0},
  {0x0221, 0x08, 0, "G_E", false, 0, 0},
  {0x0224, 0x04, 0, "G_A", false, 0, 0},
  {0x0226, 0x16, 0, "G_S", false, 0, 0},
  {0x0225, 0x07, 0, "G_D", false, 0, 0},
  {0x022A, 0x15, 0, "G_R", false, 0, 0},
  {0x0192, 0x2B, 0, "G_TAB", false, 0, 0},
  {0x018A, 0, MOD_LALT, "G_L_ALT", false, 0, 0},

  // Merc keypad * / Local Machine Browser
  {0x0194, 0, 0, "K_NUMPAD_STAR", false, 0, 0}
};

constexpr size_t CONSUMER_COUNT =
  sizeof(consumerKeys) / sizeof(consumerKeys[0]);

// ============================================================
// KEYBOARD INPUT STATE
// ============================================================

uint8_t inputModifiers = 0;
uint8_t inputKeys[MAX_KEYS] = {0};
uint8_t inputKeyCount = 0;

bool inputRollover = false;

uint8_t heldModifiers = 0;
uint8_t heldKeys[MAX_KEYS] = {0};

// ============================================================
// LATCHED KEYBOARD OUTPUT STATE
// A held key keeps the mapping selected on keydown even if Num Lock changes.
//
// Each physical keyboard usage retains the output selected
// when it was first pressed.
//
// This prevents Num Lock changes from remapping held keys.
// ============================================================

struct ActiveKeyboardKey {
  uint8_t input;
  uint8_t output;
  uint8_t modifier;
};

ActiveKeyboardKey activeKeyboard[MAX_KEYS] = {};

uint8_t activeKeyboardCount = 0;

// ============================================================
// CONSUMER MEDIA OUTPUT STATE
// ============================================================

bool starMediaActive = false;
// Tracks standard media output for USB disconnect cleanup
uint16_t activeMediaUsage = 0;

// ============================================================
// WINDOWS OUTPUT STATE
// ============================================================

uint8_t outputModifiers = 0;
uint8_t outputKeys[MAX_KEYS] = {0};

// ============================================================
// HELPERS
// ============================================================

bool containsKey(
  const uint8_t *keys,
  uint8_t count,
  uint8_t key
) {
  for (uint8_t i = 0; i < count; i++) {
    if (keys[i] == key) {
      return true;
    }
  }

  return false;
}

const KeyMapping *findGamingKey(uint8_t usage) {

  for (size_t i = 0; i < GAMING_KEY_COUNT; i++) {
    if (gamingKeys[i].input == usage) {
      return &gamingKeys[i];
    }
  }

  return nullptr;
}

const KeypadMapping *findKeypadKey(uint8_t usage) {

  for (size_t i = 0; i < KEYPAD_COUNT; i++) {
    if (keypadKeys[i].input == usage) {
      return &keypadKeys[i];
    }
  }

  return nullptr;
}

int findActiveKeyboardKey(uint8_t usage) {

  for (uint8_t i = 0; i < activeKeyboardCount; i++) {
    if (activeKeyboard[i].input == usage) {
      return i;
    }
  }

  return -1;
}

void addOutputKey(
  uint8_t *keys,
  uint8_t &count,
  uint8_t key
) {
  if (key == 0) {
    return;
  }

  if (containsKey(keys, count, key)) {
    return;
  }

  if (count < MAX_KEYS) {
    keys[count++] = key;
  }
}

// ============================================================
// SERIAL DIAGNOSTICS
// ============================================================

void printInputEvent(
  const char *name,
  bool pressed,
  uint16_t page,
  uint16_t usage
) {
    if (!DEBUG_KEYS) return;
    Serial.printf(
      "IN %-8s %-12s page=0x%04X usage=0x%04X\n",
      pressed ? "DOWN" : "UP",
      name,
      page,
      usage
    );
}

void printOutputEvent(
  bool pressed,
  uint8_t usage,
  bool modifier
) {
    if (!DEBUG_KEYS) return;
    Serial.printf(
      "WIN %-8s %s0x%02X\n",
      pressed ? "DOWN" : "UP",
      modifier ? "MOD " : "KEY ",
      usage
    );
}

// ============================================================
// SELECT OUTPUT FOR A NEW KEYBOARD PRESS
// ============================================================

void selectKeyboardOutput(
  uint8_t input,
  uint8_t &output,
  uint8_t &modifier
) {
  output = 0;
  modifier = 0;

  // Numeric keypad takes priority when Num Lock is ON.
  // This is applied to the original input usage.
  if (numLockOn) {

    const KeypadMapping *keypad =
      findKeypadKey(input);

    if (keypad != nullptr) {
      output = keypad->output;
      return;
    }
  }

  // Existing gaming-pad translation
  const KeyMapping *gaming =
    findGamingKey(input);

  if (gaming != nullptr) {
    output = gaming->output;
    modifier = gaming->modifier;
    return;
  }

  // Merc keypad / : Close active application when Num Lock OFF
  if (input == 0x78 && !numLockOn) {
    output = 0x3D;       // F4
    modifier = MOD_LALT; // Left Alt
    return;
  }

  // Original keyboard passthrough
  output = input;

}

// ============================================================
// BUILD AND SEND WINDOWS REPORT
// ============================================================

void rebuildOutput() {

  uint8_t newModifiers = heldModifiers;

  uint8_t newKeys[MAX_KEYS] = {0};
  uint8_t count = 0;

  // ----------------------------------------------------------
  // Keyboard interface
  // ----------------------------------------------------------

  for (uint8_t i = 0; i < activeKeyboardCount; i++) {

    const ActiveKeyboardKey &key =
      activeKeyboard[i];

    if (key.modifier != 0) {
      newModifiers |= key.modifier;
    }

    if (key.output != 0) {
      addOutputKey(
        newKeys,
        count,
        key.output
      );
    }
  }

  // ----------------------------------------------------------
  // Consumer Control interface
  // ----------------------------------------------------------

  for (size_t i = 0; i < CONSUMER_COUNT; i++) {

    if (!consumerKeys[i].pressed) {
      continue;
    }

    if (consumerKeys[i].activeModifier != 0) {
      newModifiers |= consumerKeys[i].activeModifier;
    }
    else {
      addOutputKey(
        newKeys,
        count,
        consumerKeys[i].activeOutput
      );
    }
  }

  // ----------------------------------------------------------
  // Log modifier changes
  // ----------------------------------------------------------

  uint8_t changedModifiers =
    outputModifiers ^ newModifiers;

  for (uint8_t bit = 0; bit < 8; bit++) {

    uint8_t mask = 1u << bit;

    if (changedModifiers & mask) {

      printOutputEvent(
        (newModifiers & mask) != 0,
        0xE0 + bit,
        true
      );
    }
  }

  // ----------------------------------------------------------
  // Log released output keys
  // ----------------------------------------------------------

  for (uint8_t i = 0; i < MAX_KEYS; i++) {

    uint8_t key = outputKeys[i];

    if (
      key != 0 &&
      !containsKey(newKeys, count, key)
    ) {
      printOutputEvent(false, key, false);
    }
  }

  // ----------------------------------------------------------
  // Log newly pressed output keys
  // ----------------------------------------------------------

  for (uint8_t i = 0; i < count; i++) {

    uint8_t key = newKeys[i];

    if (!containsKey(outputKeys, MAX_KEYS, key)) {
      printOutputEvent(true, key, false);
    }
  }

  // ----------------------------------------------------------
  // Check report changes
  // ----------------------------------------------------------

  bool changed =
    newModifiers != outputModifiers;

  for (uint8_t i = 0; i < MAX_KEYS; i++) {

    if (newKeys[i] != outputKeys[i]) {
      changed = true;
    }
  }

  if (!changed) {
    return;
  }

  // ----------------------------------------------------------
  // Send Windows keyboard report
  // ----------------------------------------------------------

  Keyboard.set_modifier(newModifiers);

  Keyboard.set_key1(newKeys[0]);
  Keyboard.set_key2(newKeys[1]);
  Keyboard.set_key3(newKeys[2]);
  Keyboard.set_key4(newKeys[3]);
  Keyboard.set_key5(newKeys[4]);
  Keyboard.set_key6(newKeys[5]);

  Keyboard.send_now();

  outputModifiers = newModifiers;

  memcpy(
    outputKeys,
    newKeys,
    sizeof(outputKeys)
  );
}

// ============================================================
// UPDATE LATCHED KEYBOARD STATE
// ============================================================

void updateKeyboardState() {

  // ----------------------------------------------------------
  // Remove released physical inputs
  // ----------------------------------------------------------

  for (uint8_t i = 0; i < activeKeyboardCount;) {

    uint8_t usage = activeKeyboard[i].input;

    if (!containsKey(inputKeys, inputKeyCount, usage)) {

      const KeyMapping *mapping =
        findGamingKey(usage);

      printInputEvent(
        mapping ? mapping->name : "K_KEY",
        false,
        0x0007,
        usage
      );

      // Compact active array
      for (
        uint8_t j = i;
        j + 1 < activeKeyboardCount;
        j++
      ) {
        activeKeyboard[j] = activeKeyboard[j + 1];
      }

      activeKeyboardCount--;
    }
    else {
      i++;
    }
  }

  // ----------------------------------------------------------
  // Add newly pressed physical inputs
  // ----------------------------------------------------------

  for (uint8_t i = 0; i < inputKeyCount; i++) {

    uint8_t usage = inputKeys[i];

    if (usage == 0) {
      continue;
    }

    if (findActiveKeyboardKey(usage) >= 0) {
      continue;
    }

    if (activeKeyboardCount >= MAX_KEYS) {
      continue;
    }

    uint8_t output = 0;
    uint8_t modifier = 0;

    selectKeyboardOutput(
      usage,
      output,
      modifier
    );

    ActiveKeyboardKey &active =
      activeKeyboard[activeKeyboardCount++];

    active.input = usage;
    active.output = output;
    active.modifier = modifier;

    const KeyMapping *mapping =
      findGamingKey(usage);

    printInputEvent(
      mapping ? mapping->name : "K_KEY",
      true,
      0x0007,
      usage
    );

    if (DEBUG_KEYS && numLockOn &&
    findKeypadKey(usage) != nullptr) {

      Serial.printf(
        "MAP NUMLOCK ON input=0x%02X output=0x%02X\n",
        usage,
        output
      );
    }
  }

  // ----------------------------------------------------------
  // Update regular modifiers
  // ----------------------------------------------------------

  uint8_t modifierChanges =
    heldModifiers ^ inputModifiers;

  for (uint8_t bit = 0; bit < 8; bit++) {

    uint8_t mask = 1u << bit;

    if (modifierChanges & mask) {

      printInputEvent(
        "K_MOD",
        (inputModifiers & mask) != 0,
        0x0007,
        0xE0 + bit
      );
    }
  }

  heldModifiers = inputModifiers;

  memcpy(
    heldKeys,
    inputKeys,
    sizeof(heldKeys)
  );

  rebuildOutput();
}

// ============================================================
// CONSUMER CONTROL INPUT
// Only the active media usage may release the shared media output.
// The Merc also reports UP for inactive media usages.
// ============================================================

void processConsumer(
  uint16_t usage,
  bool pressed
) {
// ============================================================
// V6: STANDARD MEDIA BUTTONS
// ============================================================

  uint16_t mediaCode = 0;

  switch (usage) {
    case 0x00E9: // Volume Up
      mediaCode = 0xE4E9;
      break;

    case 0x00EA: // Volume Down
      mediaCode = 0xE4EA;
      break;

    case 0x00E2: // Mute
      mediaCode = 0xE4E2;
      break;

    case 0x00B6: // Previous Track
      mediaCode = 0xE4B6;
      break;

    case 0x00CD: // Play/Pause
      mediaCode = 0xE4CD;
      break;

    case 0x00B7: // Stop
      mediaCode = 0xE4B7;
      break;

    case 0x00B5: // Next Track
      mediaCode = 0xE4B5;
      break;

    case 0x0183: // Zboard button, reserved
      return;

    default:
      break;
  }

  if (mediaCode != 0) {
    if (pressed) {
      if (activeMediaUsage != usage) {
        Keyboard.set_media(mediaCode);
        activeMediaUsage = usage;

        if (DEBUG_KEYS) {
          Serial.printf(
            "MEDIA DOWN usage=0x%04X\n",
            usage
          );
        }
      }
    }
    else {
      if (activeMediaUsage == usage) {
        Keyboard.set_media(0);
        activeMediaUsage = 0;

        if (DEBUG_KEYS) {
          Serial.printf(
            "MEDIA UP usage=0x%04X\n",
            usage
          );
        }
      }
    }

    return;
  }

  for (size_t i = 0; i < CONSUMER_COUNT; i++) {

    ConsumerMapping &key = consumerKeys[i];

    if (key.input != usage) {
      continue;
    }

    if (key.pressed == pressed) {
      return;
    }

    key.pressed = pressed;

    printInputEvent(
      key.name,
      pressed,
      0x000C,
      usage
    );

    // --------------------------------------------------------
    // Merc keypad * / Local Machine Browser
    // --------------------------------------------------------

    if (usage == STAR_CONSUMER_USAGE) {

      if (pressed) {

        if (numLockOn) {

          // Standard numeric keypad Multiply
          key.activeOutput = 0x55;
          key.activeModifier = 0;

          if (DEBUG_KEYS) {
            Serial.println(
              "MAP NUMLOCK ON STAR -> KEYPAD MULTIPLY"
            );
          }

          rebuildOutput();
        }
        else {

          // Original Local Machine Browser function
          key.activeOutput = 0;
          key.activeModifier = 0;

          Keyboard.set_media(STAR_MEDIA_CODE);
          starMediaActive = true;

          if (DEBUG_KEYS) {
            Serial.println(
              "WIN DOWN CONSUMER 0x0194"
            );
          }
        }
      }
      else {

        // Release whichever output was selected at keydown.
        if (starMediaActive) {

          Keyboard.set_media(0);
          starMediaActive = false;

          if (DEBUG_KEYS) {
            Serial.println(
              "WIN UP CONSUMER 0x0194"
            );
          }
        }

        key.activeOutput = 0;
        key.activeModifier = 0;

        rebuildOutput();
      }

      return;
    }

    // --------------------------------------------------------
    // Existing Consumer Control gaming mappings
    // --------------------------------------------------------

    if (pressed) {

      key.activeOutput = key.output;
      key.activeModifier = key.modifier;
    }
    else {

      key.activeOutput = 0;
      key.activeModifier = 0;
    }

    rebuildOutput();
    return;
  }
  // Ignore the frequent zero-valued reports for unhandled usages.
  if (DEBUG_KEYS && pressed) {
    Serial.printf("UNKNOWN CONSUMER DOWN usage=0x%04X\n", usage);
  }
}

// Draw status only on connection changes, outside USB Host callbacks.
void updateLCDConnectionStatus() {
  if (
    displayStatusInitialized &&
    mercConnected == displayedConnectionState
  ) {
    return;
  }

  // Clear only the status area
  tft.fillRect(0, 100, 320, 40, ST77XX_BLACK);

  tft.setTextSize(2);
  tft.setCursor(10, 105);

  if (mercConnected) {
    tft.setTextColor(ST77XX_GREEN);
    tft.print("CONNECTED");
  }
  else {
    tft.setTextColor(ST77XX_RED);
    tft.print("DISCONNECTED");
  }

  displayedConnectionState = mercConnected;
  displayStatusInitialized = true;
}

// ============================================================
// ROTARY ENCODER PROCESSING
// ============================================================

// Nonblocking encoder polling avoids delays in USB Host processing.
void updateEncoder() {
  // ----------------------------------------------------------
  // Rotation
  // ----------------------------------------------------------

  int currentS1 = digitalRead(ENC_S1);

  if (currentS1 != lastEncoderS1) {
    if (currentS1 == LOW) {
      if (digitalRead(ENC_S2) == LOW) {
        if (DEBUG_KEYS) Serial.println("ENCODER CLOCKWISE");
      }
      else {
        if (DEBUG_KEYS) Serial.println("ENCODER ANTICLOCKWISE");
      }
    }

    lastEncoderS1 = currentS1;
  }

  // ----------------------------------------------------------
  // Push button with nonblocking debounce
  // ----------------------------------------------------------

  bool currentButton = digitalRead(ENC_KEY);

  if (currentButton != encoderButtonRaw) {
    encoderButtonRaw = currentButton;
    encoderButtonChangedAt = millis();
  }

  if (
    millis() - encoderButtonChangedAt >= ENCODER_DEBOUNCE_MS &&
    encoderButtonStable != encoderButtonRaw
  ) {
    encoderButtonStable = encoderButtonRaw;

    if (DEBUG_KEYS) {
      Serial.println(encoderButtonStable == LOW
        ? "ENCODER BUTTON PRESSED" : "ENCODER BUTTON RELEASED");
    }
  }
}

// ============================================================
// HID DRIVER
// ============================================================

class MercProxy : public USBHIDInput {
public:
  MercProxy(USBHost &host) {
    (void)host;
    USBHIDParser::driver_ready_for_hid_collection(this);
  }

  // One-byte keyboard LED Output report; buffer persists across queued transfer.
  void syncLEDs() {
    if (keyboardParser == nullptr || ledTransferPending) {
      return;
    }

    uint8_t desiredLEDs = keyboard_leds & 0x07;

    if (ledStateValid && desiredLEDs == lastSentLEDs) {
      return;
    }

    ledReport = desiredLEDs;

    bool queued = keyboardParser->sendControlPacket(
      0x21,
      0x09,
      0x0200,
      keyboardParser->interfaceNumber(),
      1,
      &ledReport
    );

    if (queued) {
      ledTransferPending = true;
      lastSentLEDs = desiredLEDs;
      ledStateValid = true;

      if (DEBUG_KEYS) {
        Serial.printf(
          "MERC LED SYNC queued: 0x%02X\n",
          desiredLEDs
        );
      }
    }
  }

bool hid_process_control(
  const Transfer_t *transfer
) override {
  (void)transfer;

  if (ledTransferPending) {
    ledTransferPending = false;

    if (DEBUG_KEYS) {
      Serial.println("MERC LED transfer completed");
    }

    return true;
  }

  return false;
}
protected:

  hidclaim_t claim_collection(
    USBHIDParser *driver,
    Device_t *dev,
    uint32_t topusage
  ) override {

    (void)driver;

    if (
      dev->idVendor != MERC_VID ||
      dev->idProduct != MERC_PID
    ) {
      return CLAIM_NO;
    }

if (topusage == 0x00010006) {
  Serial.println("Merc keyboard connected");
  mercConnected = true;
  keyboardParser = driver;
  ledTransferPending = false;
  ledStateValid = false;
  if (DEBUG_KEYS) {
    Serial.printf(
      "Merc keyboard interface number: %u\n",
      driver->interfaceNumber()
    );


    const uint8_t *descriptor =
      driver->getHIDReportDescriptor();

    uint16_t length =
      driver->getHIDReportDescriptorSize();

    Serial.printf(
      "Keyboard HID descriptor length: %u bytes\n",
      length
    );

    if (descriptor != nullptr && length > 0) {
      Serial.println("Keyboard HID report descriptor:");

      for (uint16_t i = 0; i < length; i++) {
        Serial.printf("%02X ", descriptor[i]);

        if ((i + 1) % 16 == 0) {
          Serial.println();
        }
      }

      Serial.println();
      Serial.println("End of HID descriptor");
    }
    else {
      Serial.println("Keyboard HID descriptor unavailable");
    }
  }

  return CLAIM_REPORT;
}

    if (topusage == 0x000C0001) {

      Serial.println("Merc Consumer Control connected");
      return CLAIM_REPORT;
    }

    return CLAIM_NO;
  }

  // ==========================================================
  // HID INPUT BEGIN
  // ==========================================================

  void hid_input_begin(
    uint32_t topusage,
    uint32_t type,
    int lgmin,
    int lgmax
  ) override {

    (void)lgmin;
    (void)lgmax;

    currentTopUsage = topusage;
    currentGroupType = type;

    if (
      topusage == 0x00010000 &&
      type == 2
    ) {

      inputModifiers = 0;
      inputKeyCount = 0;
      inputRollover = false;

      memset(
        inputKeys,
        0,
        sizeof(inputKeys)
      );
    }
  }

  // ==========================================================
  // HID INPUT DATA
  // ==========================================================

  void hid_input_data(
    uint32_t usage,
    int32_t value
  ) override {

    uint16_t page = usage >> 16;
    uint16_t code = usage & 0xFFFF;

    // --------------------------------------------------------
    // Keyboard modifiers
    // --------------------------------------------------------

    if (
      page == 0x07 &&
      code >= 0xE0 &&
      code <= 0xE7
    ) {

      if (value != 0) {

        inputModifiers |=
          (1u << (code - 0xE0));
      }

      return;
    }

    // --------------------------------------------------------
    // Keyboard key array
    // --------------------------------------------------------

    if (page == 0x07) {

      // USB HID ErrorRollOver
      if (code == 0x01 && value != 0) {

        inputRollover = true;
        return;
      }

      if (
        code != 0 &&
        value != 0 &&
        inputKeyCount < MAX_KEYS
      ) {

        inputKeys[inputKeyCount++] = code;
      }

      return;
    }

    // --------------------------------------------------------
    // Consumer Control
    // --------------------------------------------------------

    if (page == 0x0C) {

      processConsumer(
        code,
        value != 0
      );

      return;
    }
  }

  // ==========================================================
  // HID INPUT END
  // ==========================================================

  void hid_input_end() override {

    if (
      currentTopUsage == 0x00010000 &&
      currentGroupType == 0
    ) {

      if (inputRollover) {

        Serial.println(
          "WARNING: Merc keyboard ErrorRollOver"
        );

        return;
      }

      updateKeyboardState();
    }
  }

  // ==========================================================
  // DISCONNECT
  // ==========================================================

  void disconnect_collection(
    Device_t *dev
  ) override {

    (void)dev;

    Serial.println("Merc HID disconnected");
    mercConnected = false;
    // Release any active standard media key
    if (activeMediaUsage != 0) {
      Keyboard.set_media(0);
      activeMediaUsage = 0;

      if (DEBUG_KEYS) {
        Serial.println("WIN UP MEDIA (disconnect)");
      }
    }
    keyboardParser = nullptr;
    ledTransferPending = false;
    ledStateValid = false;


    heldModifiers = 0;
    inputModifiers = 0;
    inputKeyCount = 0;
    inputRollover = false;

    memset(
      inputKeys,
      0,
      sizeof(inputKeys)
    );

    memset(
      heldKeys,
      0,
      sizeof(heldKeys)
    );

    memset(
      activeKeyboard,
      0,
      sizeof(activeKeyboard)
    );

    activeKeyboardCount = 0;

    for (size_t i = 0; i < CONSUMER_COUNT; i++) {

      consumerKeys[i].pressed = false;
      consumerKeys[i].activeOutput = 0;
      consumerKeys[i].activeModifier = 0;
    }

    if (starMediaActive) {

      Keyboard.set_media(0);
      starMediaActive = false;

      if (DEBUG_KEYS) {
        Serial.println(
          "WIN UP CONSUMER 0x0194"
        );
      }
    }

    rebuildOutput();
  }
private:
  uint32_t currentTopUsage = 0;
  uint32_t currentGroupType = 0;

  USBHIDParser *keyboardParser = nullptr;

  uint8_t ledReport = 0;
  uint8_t lastSentLEDs = 0;

  bool ledTransferPending = false;
  bool ledStateValid = false;
};

// ============================================================
// CREATE PROXY
// ============================================================

MercProxy mercProxy(myusb);

// ============================================================
// SETUP
// ============================================================

void setup() {

  Serial.begin(115200);

  while (!Serial && millis() < 3000) {
  }

  Serial.println();
  Serial.println("MERC ADAPTER LCD + ENCODER v1.0");
  Serial.println("Teensy 4.1");
  Serial.println();

  // Initialise LCD
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  tft.init(172, 320);
  tft.setRotation(1);

  tft.fillScreen(ST77XX_BLACK);

  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(10, 20);
  tft.println("MERC ADAPTER");

  tft.setTextColor(ST77XX_GREEN);
  tft.setCursor(10, 60);
  tft.println("LCD V1");

  // Initialise rotary encoder
  pinMode(ENC_S1, INPUT_PULLUP);
  pinMode(ENC_S2, INPUT_PULLUP);
  pinMode(ENC_KEY, INPUT_PULLUP);

  lastEncoderS1 = digitalRead(ENC_S1);

  encoderButtonRaw = digitalRead(ENC_KEY);
  encoderButtonStable = encoderButtonRaw;

  Keyboard.begin();
  Keyboard.releaseAll();

  myusb.begin();

  Serial.println("Waiting for Merc...");
}

// ============================================================
// MAIN LOOP
// ============================================================

void loop() {
  myusb.Task();
  updateEncoder();
  updateLCDConnectionStatus();

  mercProxy.syncLEDs();

  // Read Windows keyboard LED state
  uint8_t currentLEDs = keyboard_leds;

  if (currentLEDs != previousLEDs) {

    previousLEDs = currentLEDs;

    numLockOn =
      (currentLEDs & 0x01) != 0;

    if (DEBUG_KEYS) {
      Serial.printf(
        "WINDOWS LED: 0x%02X NUM=%s CAPS=%s SCROLL=%s\n",
        currentLEDs,
        numLockOn ? "ON" : "OFF",
        (currentLEDs & 0x02) ? "ON" : "OFF",
        (currentLEDs & 0x04) ? "ON" : "OFF"
      );
    }

  }
}
#include "DisplayMenu.h"
#include "ProfileManager.h"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

namespace {
constexpr uint8_t TFT_CS = 10;
constexpr uint8_t TFT_DC = 8;
constexpr uint8_t TFT_RST = 9;
constexpr uint8_t TFT_BL = 7;
constexpr uint8_t ENC_S1 = 2;
constexpr uint8_t ENC_S2 = 3;
constexpr uint8_t ENC_KEY = 4;
constexpr uint32_t BUTTON_DEBOUNCE_MS = 20;
Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);
}

DisplayMenu displayMenu;

void DisplayMenu::begin(bool debugEnabled, const char *firmwareVersion) {
  debug_ = debugEnabled;
  firmwareVersion_ = (firmwareVersion && firmwareVersion[0])
    ? firmwareVersion : "Unknown";
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH); // DFR0995 backlight is active HIGH.
  tft.init(172, 320);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  pinMode(ENC_S1, INPUT_PULLUP);
  pinMode(ENC_S2, INPUT_PULLUP);
  pinMode(ENC_KEY, INPUT_PULLUP);
  lastS1_ = digitalRead(ENC_S1);
  buttonRaw_ = digitalRead(ENC_KEY);
  buttonStable_ = buttonRaw_;
  buttonChangedAt_ = millis();
  lastEncoderActivityAt_ = millis();
  displayStartedAt_ = millis();
  startupRefreshPending_ = true;
}
// ============================================================
// LCD SCREEN DRAWING
// ============================================================

void DisplayMenu::drawTabs() {
  // Three equal-width tabs. Yellow identifies the selected tab.
  const char *names[] = {"STATUS", "DETAILS", "PROFILES"};
  const int16_t widths[] = {106, 107, 107};
  int16_t x = 0;
  for (uint8_t i = 0; i < SCREEN_COUNT; i++) {
    bool selected = (currentScreen_ == i);
    uint16_t background = selected ? ST77XX_YELLOW : 0x2104;
    uint16_t foreground = selected ? ST77XX_BLACK : ST77XX_WHITE;
    tft.fillRect(x, 0, widths[i], 30, background);
    tft.setTextSize(1);
    tft.setTextColor(foreground);
    // Centre labels in their tab, allowing for 6 px per character.
    int16_t textWidth = strlen(names[i]) * 6;
    tft.setCursor(x + (widths[i] - textWidth) / 2, 11);
    tft.print(names[i]);
    x += widths[i];
  }
}

void DisplayMenu::drawScreen() {
  tft.fillScreen(ST77XX_BLACK);
  drawTabs();

  if (currentScreen_ == 0) {
    // Status page retains the verified connection and lock indicators.
    statusDrawn_ = false;
    displayedLockState_ = 0xFF;
    drawActiveProfile();
  }
  else if (currentScreen_ == 1) {
    // Compact information layout, kept above the enclosure's lower sightline.
    tft.setTextSize(2);
    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(10, 45);
    tft.println("ADAPTER INFO");
    tft.setCursor(10, 72);
    tft.println("Teensy 4.1");
    tft.setCursor(10, 99);
    tft.print("Firmware v");
    tft.println(firmwareVersion_);
  }
  else {
    if (profileActionFocused_) {
      drawProfileAction();
    } else {
      drawProfileList();
    }
  }
  screenChanged_ = false;
}

void DisplayMenu::drawProfileList() {
  const size_t totalRows = profileManager.count() + 1; // Includes Back.
  constexpr size_t VISIBLE_ROWS = 4;
  const int16_t rowY[] = {38, 65, 92, 119};

  // Keep selection near the second visible row where possible.
  // Clamp at the start/end to avoid empty rows during scrolling.
  const size_t maxFirst = totalRows > VISIBLE_ROWS ? totalRows - VISIBLE_ROWS : 0;
  const size_t preferredFirst = selectedProfileRow_ > 1 ? selectedProfileRow_ - 1 : 0;
  firstVisibleProfileRow_ = preferredFirst < maxFirst ? preferredFirst : maxFirst;

  for (size_t visible = 0; visible < VISIBLE_ROWS; ++visible) {
    const size_t index = firstVisibleProfileRow_ + visible;
    tft.fillRect(8, rowY[visible], 292, 25, ST77XX_BLACK);
    if (index >= totalRows) continue;
    const bool isProfile = index < profileManager.count();
    const bool invalid = isProfile &&
      profileManager.validate(index) != ProfileManager::Valid;
    const bool highlighted = profileListFocused_ && selectedProfileRow_ == index;
    const bool active = isProfile && index == profileManager.activeIndex();

    // Red always identifies invalid profiles, including blank names.
    // Back uses a muted blue background, distinct from actual profiles.
    const uint16_t background = invalid ? ST77XX_RED :
      (!isProfile ? 0x2104 : (highlighted ? ST77XX_YELLOW : ST77XX_BLACK));
    const uint16_t foreground = invalid ?
      (highlighted ? ST77XX_YELLOW : ST77XX_WHITE) :
      (!isProfile ? (highlighted ? ST77XX_YELLOW : ST77XX_WHITE) :
       (highlighted ? ST77XX_BLACK : (active ? ST77XX_GREEN : ST77XX_WHITE)));
    tft.fillRect(8, rowY[visible], 292, 25, background);
    tft.setTextSize(2);
    tft.setTextColor(foreground);
    tft.setCursor(14, rowY[visible] + 3);
    const char *name = isProfile ? profileManager.name(index) : "< Back";
    tft.print(name && name[0] ? name : "(unnamed)");
    if (active) {
      tft.setCursor(275, rowY[visible] + 3);
      tft.print("*");
    }
  }

  // Right-side scrollbar. Thumb size represents visible/total rows.
  constexpr int16_t TRACK_X = 307;
  constexpr int16_t TRACK_Y = 38;
  constexpr int16_t TRACK_H = 106;
  constexpr int16_t TRACK_W = 6;
  tft.fillRect(TRACK_X, TRACK_Y, TRACK_W, TRACK_H, 0x4208);
  if (totalRows > VISIBLE_ROWS) {
    int16_t thumbH = (int16_t)((TRACK_H * VISIBLE_ROWS) / totalRows);
    if (thumbH < 12) thumbH = 12;
    const int16_t travel = TRACK_H - thumbH;
    const int16_t thumbY = TRACK_Y +
      (int16_t)((travel * firstVisibleProfileRow_) / maxFirst);
    tft.fillRect(TRACK_X, thumbY, TRACK_W, thumbH, ST77XX_WHITE);
  }
}

void DisplayMenu::drawProfileAction() {
  // Profile activation is managed by ProfileManager.
  // The menu displays the available profile actions.
  // Use the same names as the Status page and profile list.
  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(12, 42);
  tft.print(profileManager.name(selectedProfileRow_));

  const char *actions[] = {"Activate", "Back"};
  const int16_t y[] = {80, 112};
  for (uint8_t i = 0; i < 2; i++) {
    bool selected = selectedAction_ == i;
    tft.fillRect(8, y[i], 304, 27,
                 selected ? ST77XX_YELLOW : ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setTextColor(selected ? ST77XX_BLACK : ST77XX_WHITE);
    tft.setCursor(14, y[i] + 4);
    tft.print(actions[i]);
  }
}

void DisplayMenu::update(bool mercConnected, uint8_t lockState) {
  pollEncoder();

  // Inactivity exits submenus and returns to the Status tab.
  // Use unsigned subtraction to handle millis() rollover safely.
  if ((currentScreen_ != 0 || profileListFocused_ || profileActionFocused_) &&
      (uint32_t)(millis() - lastEncoderActivityAt_) >= MENU_TIMEOUT_MS) {
    currentScreen_ = 0;
    profileListFocused_ = false;
    profileActionFocused_ = false;
    screenChanged_ = true;
  }
  // Refresh the initial screen once after LCD startup.
  // Nonblocking: USB Host processing continues normally.
  if (startupRefreshPending_ &&
      millis() - displayStartedAt_ >= 300) {

    startupRefreshPending_ = false;
    screenChanged_ = true;
  }

  // Redraw only when the selected screen changes
  if (screenChanged_) {
    drawScreen();
  }

  // Connection status belongs to Screen 1 only
  if (currentScreen_ == 0) {
    if (!statusDrawn_ || mercConnected != shownConnected_) {
      drawConnectionStatus(mercConnected);

      shownConnected_ = mercConnected;
      statusDrawn_ = true;
    }

    if ((lockState & 0x07) != displayedLockState_) {
      drawLockStatus(lockState);
      displayedLockState_ = lockState & 0x07;
    }
  }
}

void DisplayMenu::drawConnectionStatus(bool connected) {
  // Clear the keyboard status line
  tft.fillRect(0, 34, 320, 29, ST77XX_BLACK);

  tft.setTextSize(2);
  tft.setCursor(10, 40);

  tft.setTextColor(
    connected ? ST77XX_GREEN : ST77XX_RED
  );

  tft.print(
    connected
      ? "KEYBOARD CONNECTED"
      : "KEYBOARD DISCONNECTED"
  );
}

void DisplayMenu::drawActiveProfile() {
  // ProfileManager is the single source of truth for the selected name.
  // The displayed profile is the active keyboard mapping profile.
  tft.fillRect(0, 67, 320, 30, ST77XX_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 73);
  tft.setTextColor(ST77XX_WHITE);
  tft.print("PROFILE: ");
  tft.setTextColor(ST77XX_GREEN);
  tft.print(profileManager.name(profileManager.activeIndex()));
}

// ============================================================
// WINDOWS LOCK KEY INDICATORS
// ============================================================

void DisplayMenu::drawLockStatus(uint8_t lockState) {
  const char *labels[] = {
    "NUM",
    "CAPS",
    "SCRL"
  };

  const uint8_t masks[] = {
    0x01,
    0x02,
    0x04
  };

  const int16_t positions[] = {
    10,
    112,
    220
  };

  for (uint8_t i = 0; i < 3; i++) {
    int16_t x = positions[i];

    tft.fillRect(x, 110, 90, 25, ST77XX_BLACK);

    tft.setTextSize(2);
    tft.setCursor(x, 112);

    tft.setTextColor(
      (lockState & masks[i])
        ? ST77XX_GREEN
        : 0x8410  // Grey
    );

    tft.print(labels[i]);
  }
}

void DisplayMenu::pollEncoder() {
  // Retain the direction logic verified on the CE09436 module.
  int currentS1 = digitalRead(ENC_S1);
  if (currentS1 != lastS1_) {
    if (currentS1 == LOW) {
      lastEncoderActivityAt_ = millis();
      bool clockwise = digitalRead(ENC_S2) == LOW;

      if (profileActionFocused_) {
        // Toggle between Activate and Back.
        selectedAction_ = (selectedAction_ + 1) % 2;
      }
      else if (profileListFocused_) {
        // In list mode, rotation moves the highlighted row, not the tab.
        const size_t totalRows = profileManager.count() + 1;
        selectedProfileRow_ = clockwise
          ? (selectedProfileRow_ + 1) % totalRows
          : (selectedProfileRow_ + totalRows - 1) % totalRows;
      }
      else {
        currentScreen_ = clockwise
          ? (currentScreen_ + 1) % SCREEN_COUNT
          : (currentScreen_ + SCREEN_COUNT - 1) % SCREEN_COUNT;
      }

      screenChanged_ = true;

      if (debug_) {
        Serial.println(
          clockwise
            ? "ENCODER CLOCKWISE"
            : "ENCODER ANTICLOCKWISE"
        );
      }
    }
    lastS1_ = currentS1;
  }

  // Nonblocking button debounce, preserving USB Host responsiveness.
  bool currentButton = digitalRead(ENC_KEY);
  if (currentButton != buttonRaw_) {
    buttonRaw_ = currentButton;
    buttonChangedAt_ = millis();
  }
  if (millis() - buttonChangedAt_ >= BUTTON_DEBOUNCE_MS &&
      buttonStable_ != buttonRaw_) {
    buttonStable_ = buttonRaw_;
    lastEncoderActivityAt_ = millis();
    if (buttonStable_ == LOW && currentScreen_ == 2) {
      if (profileActionFocused_) {
        if (selectedAction_ == 0) {
          // Activate the selected profile if validation succeeds.
          profileManager.select(selectedProfileRow_);
        }
        // Activate and Back both return to the same highlighted list row.
        profileActionFocused_ = false;
        screenChanged_ = true;
      }
      else if (!profileListFocused_) {
        profileListFocused_ = true;
        selectedProfileRow_ = profileManager.activeIndex();
        screenChanged_ = true;
      }
      else if (selectedProfileRow_ == profileManager.count()) {
        profileListFocused_ = false;
        screenChanged_ = true;
      }
      else {
        profileActionFocused_ = true;
        selectedAction_ = 0;
        screenChanged_ = true;
      }
    }
    if (debug_) {
      Serial.println(buttonStable_ == LOW
        ? "ENCODER BUTTON PRESSED" : "ENCODER BUTTON RELEASED");
    }
  }
}

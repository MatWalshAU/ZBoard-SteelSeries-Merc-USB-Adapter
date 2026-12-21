#include "DisplayMenu.h"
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

void DisplayMenu::begin(bool debugEnabled) {
  debug_ = debugEnabled;
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH); // DFR0995 backlight is active HIGH.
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

  pinMode(ENC_S1, INPUT_PULLUP);
  pinMode(ENC_S2, INPUT_PULLUP);
  pinMode(ENC_KEY, INPUT_PULLUP);
  lastS1_ = digitalRead(ENC_S1);
  buttonRaw_ = digitalRead(ENC_KEY);
  buttonStable_ = buttonRaw_;
  buttonChangedAt_ = millis();
  displayStartedAt_ = millis();
  startupRefreshPending_ = true;
}
// ============================================================
// LCD SCREEN DRAWING
// ============================================================

void DisplayMenu::drawScreen() {
  tft.fillScreen(ST77XX_BLACK);

  tft.setTextSize(2);
  tft.setTextColor(ST77XX_WHITE);

  tft.setCursor(10, 20);
  tft.println("MERC ADAPTER");

  if (currentScreen_ == 0) {
    // Screen 1: Keyboard connection and lock indicators
    statusDrawn_ = false;
    displayedLockState_ = 0xFF;
  }
  else {
    // Screen 2: Adapter information
    tft.setTextColor(ST77XX_YELLOW);
    tft.setCursor(10, 60);
    tft.println("ADAPTER INFO");

    tft.setTextColor(ST77XX_WHITE);
    tft.setCursor(10, 100);
    tft.println("Teensy 4.1");
  }

  screenChanged_ = false;
}
void DisplayMenu::update(bool mercConnected, uint8_t lockState) {
  pollEncoder();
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
  tft.fillRect(0, 50, 320, 35, ST77XX_BLACK);

  tft.setTextSize(2);
  tft.setCursor(10, 60);

  tft.setTextColor(
    connected ? ST77XX_GREEN : ST77XX_RED
  );

  tft.print(
    connected
      ? "KEYBOARD CONNECTED"
      : "KEYBOARD DISCONNECTED"
  );
}

// ============================================================
// WINDOWS LOCK KEY INDICATORS
// ============================================================

void DisplayMenu::drawLockStatus(uint8_t lockState) {
  Serial.printf("LCD LOCK DRAW: 0x%02X\n", lockState);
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
      bool clockwise = digitalRead(ENC_S2) == LOW;

      if (clockwise) {
        currentScreen_ =
          (currentScreen_ + 1) % SCREEN_COUNT;
      }
      else {
        currentScreen_ =
          (currentScreen_ + SCREEN_COUNT - 1) % SCREEN_COUNT;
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
    if (debug_) {
      Serial.println(buttonStable_ == LOW
        ? "ENCODER BUTTON PRESSED" : "ENCODER BUTTON RELEASED");
    }
  }
}

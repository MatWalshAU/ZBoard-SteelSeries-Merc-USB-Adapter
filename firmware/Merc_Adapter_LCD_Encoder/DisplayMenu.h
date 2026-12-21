#pragma once
#include <Arduino.h>

// Display and encoder interface. Keyboard/HID state stays in the main sketch.
class DisplayMenu {
public:
  void begin(bool debugEnabled);
  void update(bool mercConnected, uint8_t lockState);
private:
  void drawLockStatus(uint8_t lockState);
  uint8_t displayedLockState_ = 0xFF;
  void pollEncoder();
  void drawScreen();
  void drawConnectionStatus(bool connected);
  bool debug_ = false;
  // LCD navigation
  static constexpr uint8_t SCREEN_COUNT = 2;

  uint8_t currentScreen_ = 0;
  bool screenChanged_ = true;
  bool statusDrawn_ = false;
  bool shownConnected_ = false;
  int lastS1_ = HIGH;
  bool buttonRaw_ = HIGH;
  bool buttonStable_ = HIGH;
  uint32_t buttonChangedAt_ = 0;
  uint32_t displayStartedAt_ = 0;
  bool startupRefreshPending_ = true;
};

extern DisplayMenu displayMenu;

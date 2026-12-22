#pragma once
#include <Arduino.h>

// Display and encoder interface. Keyboard/HID state stays in the main sketch.
class DisplayMenu {
public:
  void begin(bool debugEnabled, const char *firmwareVersion);
  void update(bool mercConnected, uint8_t lockState);
private:
  void drawLockStatus(uint8_t lockState);
  uint8_t displayedLockState_ = 0xFF;
  void pollEncoder();
  void drawScreen();
    void drawTabs();
  void drawProfileList();
  void drawProfileAction();
  void drawConnectionStatus(bool connected);
  void drawActiveProfile();
  bool debug_ = false;
  const char *firmwareVersion_ = "Unknown";
  // LCD navigation
  static constexpr uint8_t SCREEN_COUNT = 3;

  uint8_t currentScreen_ = 0;
  bool screenChanged_ = true;
  // Profile list and activation navigation.
  // Actual mapping selection is managed by ProfileManager.
  bool profileListFocused_ = false;
  bool profileActionFocused_ = false;
  uint8_t selectedAction_ = 0; // 0 = Activate, 1 = Back
  size_t selectedProfileRow_ = 0; // 0..count()-1 profiles; count() = Back
  size_t firstVisibleProfileRow_ = 0;
  bool statusDrawn_ = false;
  bool shownConnected_ = false;
  int lastS1_ = HIGH;
  bool buttonRaw_ = HIGH;
  bool buttonStable_ = HIGH;
  uint32_t buttonChangedAt_ = 0;
  // Return to Status after 15 seconds without encoder movement or presses.
  static constexpr uint32_t MENU_TIMEOUT_MS = 15000;
  uint32_t lastEncoderActivityAt_ = 0;
  uint32_t displayStartedAt_ = 0;
  bool startupRefreshPending_ = true;
};

extern DisplayMenu displayMenu;

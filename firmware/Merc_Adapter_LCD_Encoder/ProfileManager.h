#pragma once
#include <stdint.h>
#include <stddef.h>

// Profile input identity includes the HID usage page, because the Merc
// reports gaming keys through both Keyboard (0x07) and Consumer (0x0C).
// A profile override replaces only the specified key's output.
// Unspecified keys continue using the verified Default behaviour.
struct ProfileOverride {
  uint16_t usagePage;
  uint16_t inputUsage;
  uint8_t outputUsage;
  uint8_t outputModifier;
};

struct ProfileDefinition {
  const char *name;
  const ProfileOverride *overrides;
  size_t overrideCount;
};

class ProfileManager {
public:
  // Index 0 is always the protected Default profile.
  size_t count() const;
  const char *name(size_t index) const;
  size_t activeIndex() const { return activeIndex_; }
  bool select(size_t index);
  // 0 means valid; other values identify the first invalid field.
  enum ValidationError : uint8_t {
    Valid = 0, InvalidIndex, InvalidName, InvalidTable,
    InvalidSource, InvalidOutput, DuplicateSource
  };
  ValidationError validate(size_t index) const;
  bool validateAll() const;
  bool lookupOverride(uint16_t page, uint16_t usage,
                      uint8_t &output, uint8_t &modifier) const;
private:
  size_t activeIndex_ = 0;
};

extern ProfileManager profileManager;

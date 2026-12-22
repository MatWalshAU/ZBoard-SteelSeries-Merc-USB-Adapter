#include "ProfileManager.h"
#include "Profiles.h"


namespace {
// Only the 34 verified gaming-pad source usages are eligible.
constexpr uint8_t keyboardSources[] = {
  0x59,0x5A,0x5B,0x5C,0x5D,0x5E,0x5F,0x60,0x61,0x62,0x57,
  0x76,0x46,0x79,0x77,0x54,0x63,0x6B,0x67,0x6C,0x6D,
  0x6E,0x74,0x6F,0x55
};
constexpr uint16_t consumerSources[] = {
  0x0227,0x0223,0x0221,0x0224,0x0226,0x0225,0x022A,0x0192,0x018A
};

bool supportedSource(uint16_t page, uint16_t usage) {
  if (page == 0x07) {
    for (uint8_t v : keyboardSources) if (usage == v) return true;
  } else if (page == 0x0C) {
    for (uint16_t v : consumerSources) if (usage == v) return true;
  }
  return false;
}
}

ProfileManager profileManager;

size_t ProfileManager::count() const { return CUSTOM_PROFILE_COUNT + 1; }

const char *ProfileManager::name(size_t index) const {
  if (index == 0) return "Default";
  return index < count() ? customProfiles[index - 1].name : nullptr;
}

ProfileManager::ValidationError ProfileManager::validate(size_t index) const {
  if (index >= count()) return InvalidIndex;
  if (index == 0) return Valid; // Default cannot be overridden.
  const ProfileDefinition &p = customProfiles[index - 1];
  if (!p.name || !p.name[0]) return InvalidName;
  size_t nameLength = 0;
  while (nameLength <= 14 && p.name[nameLength]) ++nameLength;
  if (nameLength > 14) return InvalidName;
  if (p.overrideCount > 34 || (p.overrideCount && !p.overrides)) return InvalidTable;
  for (size_t i = 0; i < p.overrideCount; ++i) {
    const ProfileOverride &m = p.overrides[i];
    if (!supportedSource(m.usagePage, m.inputUsage)) return InvalidSource;
    // Supports keyboard usages with optional modifier combinations.
    // Modifier-only mappings are also supported.
    // HID keyboard output, with any combination of the eight standard
    // modifier bits (Ctrl, Shift, Alt, GUI on either side).
    // Modifier-only mappings are also valid. Both zero is not valid.
    const bool validKey = m.outputUsage >= 0x04 && m.outputUsage <= 0xA4;
    const bool modifierOnly = m.outputUsage == 0 && m.outputModifier != 0;
    if (!validKey && !modifierOnly) return InvalidOutput;
    for (size_t j = 0; j < i; ++j) {
      if (p.overrides[j].usagePage == m.usagePage &&
          p.overrides[j].inputUsage == m.inputUsage) return DuplicateSource;
    }
  }
  return Valid;
}

bool ProfileManager::validateAll() const {
  for (size_t i = 1; i < count(); ++i) {
    if (validate(i) != Valid) return false;
  }
  return true;
}

bool ProfileManager::select(size_t index) {
  if (validate(index) != Valid) return false;
  activeIndex_ = index;
  return true;
}

bool ProfileManager::lookupOverride(uint16_t page, uint16_t usage,
                                    uint8_t &output, uint8_t &modifier) const {
  if (activeIndex_ == 0 || validate(activeIndex_) != Valid) return false;
  const ProfileDefinition &p = customProfiles[activeIndex_ - 1];
  for (size_t i = 0; i < p.overrideCount; ++i) {
    const ProfileOverride &m = p.overrides[i];
    if (m.usagePage == page && m.inputUsage == usage) {
      output = m.outputUsage;
      modifier = m.outputModifier;
      return true;
    }
  }
  return false;
}

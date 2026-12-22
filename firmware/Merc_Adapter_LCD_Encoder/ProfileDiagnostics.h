#pragma once
#include <Arduino.h>
#include "ProfileManager.h"

// Read-only startup diagnostics. Does not activate or change any profile.
inline const char *profileValidationMessage(ProfileManager::ValidationError error) {
  switch (error) {
    case ProfileManager::Valid:           return "VALID";
    case ProfileManager::InvalidIndex:    return "Invalid profile index";
    case ProfileManager::InvalidName:     return "Empty or overlong profile name";
    case ProfileManager::InvalidTable:    return "Missing or oversized mapping table";
    case ProfileManager::InvalidSource:   return "Unsupported gaming-pad source";
    case ProfileManager::InvalidOutput:   return "Unsupported output or modifier combination";
    case ProfileManager::DuplicateSource: return "Duplicate source mapping";
    default:                              return "Unknown validation error";
  }
}

inline void printProfileValidation() {
  Serial.println("PROFILE VALIDATION");
  Serial.println("Default: PROTECTED");
  for (size_t i = 1; i < profileManager.count(); ++i) {
    const char *profileName = profileManager.name(i);
    const auto result = profileManager.validate(i);
    Serial.printf("%s: %s", profileName ? profileName : "(unnamed)",
                  result == ProfileManager::Valid ? "VALID" : "INVALID");
    if (result != ProfileManager::Valid) {
      Serial.printf(" - %s", profileValidationMessage(result));
    }
    Serial.println();
  }
  Serial.println();
}

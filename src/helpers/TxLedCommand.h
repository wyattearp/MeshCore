#pragma once

#include <string.h>
#include <helpers/KeyValueStore.h>

// "get leds" / "set leds on|off". Returns false if the command is something else.
inline bool handleTxLedCommand(const char* command, char* reply, KeyValueStore* prefs, bool& enabled) {
  if (strcmp(command, "get leds") == 0) {
    strcpy(reply, enabled ? "> on" : "> off");
    return true;
  }
  if (strncmp(command, "set leds ", 9) != 0) return false;

  bool on = strcmp(&command[9], "on") == 0;
  if (!on && strcmp(&command[9], "off") != 0) {
    strcpy(reply, "Error: state must be on or off");
  } else if (prefs && !prefs->setByKey("leds", on ? "1" : "0")) {
    strcpy(reply, "Error: failed to save leds setting");
  } else {
    enabled = on;
    strcpy(reply, on ? "OK - leds on" : "OK - leds off");
  }
  return true;
}

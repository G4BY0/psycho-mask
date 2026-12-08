#pragma once
#include <Arduino.h>

// "#ff2a00" / "ff2a00" → 0xFF2A00
inline bool parseHexColor(const char* s, uint32_t& out) {
  if (!s) return false;
  if (*s == '#') s++;
  if (strlen(s) != 6) return false;
  uint32_t v = 0;
  for (uint8_t i = 0; i < 6; i++) {
    char c = s[i];
    v <<= 4;
    if (c >= '0' && c <= '9') v |= c - '0';
    else if (c >= 'a' && c <= 'f') v |= c - 'a' + 10;
    else if (c >= 'A' && c <= 'F') v |= c - 'A' + 10;
    else return false;
  }
  out = v;
  return true;
}

inline String hexColor(uint32_t c) {
  char buf[8];
  snprintf(buf, sizeof(buf), "#%06x", (unsigned)(c & 0xFFFFFF));
  return String(buf);
}

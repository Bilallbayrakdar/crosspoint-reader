#pragma once

#include <cstdint>

namespace arabic {

// Arabic Letter Beh: present in every Arabic font.
constexpr uint32_t PROBE = 0x0628;

// Core Arabic (U+0600-06FF), Supplement (U+0750-077F), Extended-B/A (U+0870-08FF).
constexpr bool isArabic(const uint32_t cp) {
  return (cp >= 0x0600 && cp <= 0x06FF) || (cp >= 0x0750 && cp <= 0x077F) || (cp >= 0x0870 && cp <= 0x08FF);
}

// Fast UTF-8 byte check matching isArabic():
//   0600..06FF -> D8..DB xx
//   0750..077F -> DD 90..BF
//   0870..08FF -> E0 A1 B0..BF | E0 A2..A3 xx
inline bool startsArabic(const unsigned char* p) {
  if (p[0] >= 0xD8 && p[0] <= 0xDB) return true;
  if (p[0] == 0xDD && p[1] >= 0x90) return true;
  return p[0] == 0xE0 && ((p[1] == 0xA1 && p[2] >= 0xB0) || p[1] == 0xA2 || p[1] == 0xA3);
}

inline bool containsArabic(const char* utf8) {
  if (utf8 == nullptr) return false;
  for (const auto* p = reinterpret_cast<const unsigned char*>(utf8); *p; ++p) {
    if (startsArabic(p)) return true;
  }
  return false;
}

}  // namespace arabic

#pragma once

#include "ArabicScripts.h"
#include "IndicScripts.h"

struct Utf8TextScan {
  bool rtl = false;
  bool arabic = false;
  bool complexScript = false;
  bool tokenPlanes = false;
};

// Byte-level prechecks shared by bidi resolution and complex-script layout.
inline Utf8TextScan utf8ScanText(const char* text) {
  Utf8TextScan scan;
  if (text == nullptr) return scan;
  for (const auto* p = reinterpret_cast<const unsigned char*>(text); *p; ++p) {
    if (*p >= 0xD6 && *p <= 0xDB) {
      scan.rtl = true;
      if (*p >= 0xD8) {
        scan.arabic = true;
        scan.complexScript = true;
      }
    } else if (*p == 0xDD && p[1] >= 0x90) {
      scan.rtl = true;
      scan.arabic = true;
      scan.complexScript = true;
    } else if (*p == 0xE0) {
      if (indic::startsIndic(p)) {
        scan.complexScript = true;
      } else if (arabic::startsArabic(p)) {
        scan.rtl = true;
        scan.arabic = true;
        scan.complexScript = true;
      }
    } else if (*p == 0xF4 || (*p == 0xF3 && p[1] >= 0xB0)) {
      scan.tokenPlanes = true;
    }
  }
  return scan;
}

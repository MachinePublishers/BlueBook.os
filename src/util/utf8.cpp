#include "util/utf8.hpp"

bool is_valid_utf8(const std::string& s) {
  size_t i = 0;
  while (i < s.size()) {
    unsigned char c = (unsigned char)s[i];
    if (c < 0x80) {
      i += 1;
    } else if ((c & 0xE0) == 0xC0) {
      if (i + 1 >= s.size()) return false;
      if ((s[i + 1] & 0xC0) != 0x80) return false;
      i += 2;
    } else if ((c & 0xF0) == 0xE0) {
      if (i + 2 >= s.size()) return false;
      if ((s[i + 1] & 0xC0) != 0x80) return false;
      if ((s[i + 2] & 0xC0) != 0x80) return false;
      i += 3;
    } else if ((c & 0xF8) == 0xF0) {
      if (i + 3 >= s.size()) return false;
      if ((s[i + 1] & 0xC0) != 0x80) return false;
      if ((s[i + 2] & 0xC0) != 0x80) return false;
      if ((s[i + 3] & 0xC0) != 0x80) return false;
      i += 4;
    } else {
      return false;
    }
  }
  return true;
}

size_t estimate_tokens(const std::string& s) {
  return (s.size() + 3) / 4;
}

#include"strUtils.h"

namespace str {

  std::string getFilled(int length, char c) {
    return std::string(length, c);
  }

  std::string trimRight(const std::string& s, size_t count) {
    if (count >= s.length()) {
      return "";
    }
    return s.substr(0, s.length() - count);
  }

  std::string trimLeft(const std::string& s, size_t count) {
    if (count >= s.length()) {
      return "";
    }
    return s.substr(count, s.length());
  }
}
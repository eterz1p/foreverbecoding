#pragma once
#include<string>
#include<cstddef>

namespace str {
  std::string getFilled(int length, char c);
  std::string trimRight(const std::string& s, size_t count);
  std::string trimLeft(const std::string& s, size_t count);
}
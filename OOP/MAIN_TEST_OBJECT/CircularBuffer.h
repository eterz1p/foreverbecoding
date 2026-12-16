#pragma once
#include <cstddef>
#include <array>
#include <vector>
#include <stdexcept>

template <typename T, std::size_t Size>
class CircularBuffer {
public:
  void add(const T& item) {
    buffer[head] = item;
    head = (head + 1) % Size;
    if (count < Size)
      ++count;
    else
      tail = (tail + 1) % Size; // Overwrite oldest
  }

  std::vector<T> getMessages() const {
    std::vector<T> result;
    for (std::size_t i = 0; i < count; ++i)
      result.push_back(buffer[(tail + i) % Size]);
    return result;
  }

  const T& get_latest() const {
    if (count == 0) {
      throw std::runtime_error("Buffer is empty!");
    }
    std::size_t latest_index = (head == 0) ? Size - 1 : head - 1;
    return buffer[latest_index];
  }

  const std::size_t getCount() const { return count; }

private:
  std::array<T, Size> buffer{};
  std::size_t head = 0;
  std::size_t tail = 0;
  std::size_t count = 0;
};

#pragma once
#include"CircularBuffer.h"
#include<string>
#include<vector>

class Log {
public:
  void add(const std::string& msg) {
    messages.add(msg);
  }
  const std::string& getLatest() const {
    return messages.get_latest();
  }
  std::vector<std::string> getAll() const {
    return messages.get_items();
  }
private:
  CircularBuffer<std::string, 5> messages;
};


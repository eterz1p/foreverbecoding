#pragma once
#include<string>

class InputHandler {
public:
  std::string get(const std::string& prompt = "> ");
private:
  bool cursorSaved{ false };
  std::string processInput(const std::string& input);
  void saveCursor();
  void clearInputLine();
};



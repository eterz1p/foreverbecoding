#include"InputHandler.h"
#include"Cursor.h"
#include"anis.h"

#include<iostream>
#include<algorithm>
#include<string>

std::string InputHandler::get(const std::string& prompt) {
  std::string input;

  saveCursor();
  std::cout << prompt;
  std::getline(std::cin, input);
  clearInputLine();

  return processInput(input);
}

std::string InputHandler::processInput(const std::string& raw) {
  std::string processed = raw;

  processed.erase(remove_if(processed.begin(), processed.end(), ::isspace), processed.end());
  for_each(processed.begin(), processed.end(), [](char& c) { c = static_cast<char>(::tolower(static_cast<unsigned char>(c))); });

  return processed;
}

void InputHandler::saveCursor() {
  if (cursorSaved) {
    return;
  }
  Cursor::save();
  cursorSaved = true;
}

void InputHandler::clearInputLine() {
  std::cout << Ansi::PREVIOUS_LINE << Ansi::CLEAR_LINE << std::flush;
}
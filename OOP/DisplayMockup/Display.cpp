#include"Display.h"
#include"Cursor.h"
#include"Log.h"

#include<iostream>
#include<string>
#include<vector>

void Display::render() const {
  renderLog();
}

void Display::refreshLog() const {

}

void Display::renderLog() const {
  Cursor::moveTo(log.startLine, 0);
  std::cout
    << "### LOG #######################################################\n";


  std::vector<std::string> msgs = logger.getAll();
  for (int i = 0; i < log.lengthInLines; ++i) {
    std::cout << "> " << msgs[i] << '\n';
  }
}

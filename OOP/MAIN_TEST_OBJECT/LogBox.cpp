#include"LogBox.h"

void LogBox::constructTitleBar() {
  titleBar.clear();

  std::string leftPad = str::getFilled(2, frameChar);
  titleBar += leftPad;

  // Calculate remaining space for boxName and rightPad
  int spaceLeft = boxWidth - static_cast<int>(titleBar.size());
  if (spaceLeft <= 0) {
    // No space for boxName, truncate
    titleBar = titleBar.substr(0, boxWidth);
    return;
  }

  std::string namePart = boxName.substr(0, spaceLeft);
  titleBar += namePart;

  // Update remaining space after name
  spaceLeft = boxWidth - static_cast<int>(titleBar.size());
  if (spaceLeft > 0) {
    titleBar += str::getFilled(spaceLeft, frameChar);
  }
}

void LogBox::constructBody() {
  body.clear();
  if (boxHeight <= MIN_SIZE) { // u cant even see the body.
    return;
  }

  if (boxWidth >= MIN_SIZE && boxWidth <= 4) { // box to narrow to see any messages.
    for (int current_line = 0; current_line < bodyHeight; ++current_line) {
      const std::string& narrow_line = narrowLine();
      body.push_back(narrow_line);
    }
    return;
  }


  std::vector<std::string> msgs = logs.getMessages();
  for (int current_line = 0; current_line < bodyHeight; ++current_line) {
    body.push_back(constructLine(msgs[current_line]));
  }
}

std::string LogBox::constructLine(const std::string& message) {


  if ()
  return msgLine(message);



  int emptyLinesLeft = bodyHeight - static_cast<int>(msgs.size());
  if (emptyLinesLeft)

  for (int i = 0; i < emptyLinesLeft; ++i) {
    return emptyLine();
  }

}

const std::string& LogBox::narrowLine() const {
  static const std::string width2{ frameChar, frameChar };
  static const std::string width3{ frameChar, '>', frameChar };
  static const std::string width4{ frameChar, '>', ' ', frameChar };
  static std::string defaultLine;

  switch (boxWidth) {
  case 2: return width2;
  case 3: return width3;
  case 4: return width4;
  default:
    defaultLine = std::string(boxWidth, frameChar);
    return defaultLine;
  }
}

std::string LogBox::msgLine(const std::string& msg) const {




}


std::string LogBox::emptyLine() {
  std::string result;
  return result;
}


void LogBox::constructEndBar() {
  endBar.clear();
  endBar += str::getFilled(boxWidth, frameChar);
}

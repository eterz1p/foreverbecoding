#pragma once

class Log;

struct Component {
  int startLine{};
  int lengthInLines{};
};

class Display {
public:
  Display(const Log& loggerRef) : logger(loggerRef) {}

  void render() const;

  void refreshLog() const;

private:

  void renderLog() const;

  Component log{ 0, 5 };
  
  const Log& logger;

};
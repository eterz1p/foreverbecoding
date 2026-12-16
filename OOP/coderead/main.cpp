#include "display.h"
#include "process.h"
#include <vector>


int main(int argc, char* argv[]) {
  int result{ -1 };

  if (argc == 1) { // if no command lines given set new ones
    argv[1] = const_cast<char*>("-ludo");
    argc = 2;
  }

  if (argc != 2) {
    Display::Error();
  } else {
    result = Process::Args(argc, argv);
  }
  return result;
}
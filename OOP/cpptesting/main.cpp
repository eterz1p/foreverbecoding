#include"Cursor.h"
#include"Shapes.h"
#include<iostream>

int main()
{
  Cursor::moveTo(10, 10);
  Draw::rect(20, 20, '!');

  Cursor::moveTo(10, 40);
  Draw::rect(20, 20, '!');


  std::cin.get();
  return 0;
}
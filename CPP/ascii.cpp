/*
* Prints all standard ASCII characters
* made by Eter 3.07.2025
*/
#include<iostream>
int main()
{ 
  for (int num = 33; num <= 126; ++num)
  {
    std::cout << static_cast<char>(num) << '\n';
  }
  return 0;
}
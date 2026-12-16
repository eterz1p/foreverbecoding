#include<array>
#include<iostream>

int main()
{
  std::array<int, 5> arr { 1, 2, 3, 4, 5 };

  for ( auto it = arr.rbegin(); it < arr.rend(); ++it )
  {
    std::cout << *it << '\n';
  }


  return 0;
}
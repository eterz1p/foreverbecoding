#include<iostream>
#include<cstdint>
#include<limits>

uint64_t MurmurHash3(uint64_t input)
{
  input ^= input >> 33;
  input *= 0xff51afd7ed558ccdULL;
  input ^= input >> 33;
  input *= 0xc4ceb9fe1a85ec53ULL;
  input ^= input >> 33;
  return input;
}

int main()
{

  std::cout << std::numeric_limits<uint64_t>::max() << '\n';

  std::cout << MurmurHash3(-1) << '\n';
  std::cout << MurmurHash3(std::numeric_limits<uint64_t>::max()) << '\n';
  return 0;
}
#pragma once 
#include<random>
#include<limits>
namespace Random {
  void seedRngEngine( uint64_t seed );
  uint64_t generateRandomSeed();
  std::mt19937_64& getRngEngine();
  int getRandInt( int min = std::numeric_limits<int>::min(), int max = std::numeric_limits<int>::max() );
  uint64_t MurmurHash3(uint64_t input);
}

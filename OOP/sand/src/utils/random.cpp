#include"utils/random.h"

#include<random>
#include<chrono>
#include<cstdint>

namespace Random {

  void seedRngEngine( uint64_t seed )
  {
    std::mt19937_64& mt_eng = getRngEngine();
    std::seed_seq ss{ uint32_t(seed & 0xffffffff), uint32_t(seed >> 32) };
    mt_eng.seed(ss);
  }

  uint64_t generateRandomSeed()
  {
    uint64_t time = static_cast<uint64_t> (
      std::chrono::high_resolution_clock::now().time_since_epoch().count());
    return MurmurHash3( time );
  }

  std::mt19937_64& getRngEngine()
  {
    static std::mt19937_64 mt_eng;
    return mt_eng;
  }

  int getRandInt( int min, int max ) 
  {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(getRngEngine()); 
  }

  uint64_t MurmurHash3(uint64_t input)
  {
    input ^= input >> 33;
    input *= 0xff51afd7ed558ccdULL;
    input ^= input >> 33;
    input *= 0xc4ceb9fe1a85ec53ULL;
    input ^= input >> 33;
    return input;
  }

}

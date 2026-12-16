#pragma once
#include<cstdint>
namespace SandQualia {
  struct GameState;
}

namespace SandQualia::WorldGen {
  void StartRandomness( uint64_t seed );
  void GenerateTiles( GameState& state );
}
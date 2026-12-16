#pragma once
#include"FastNoiseLite.h"
#include<vector>

 namespace Noise {
  
  void seedNoise( int new_seed );
  void freq( float new_freq );
  void noiseType( FastNoiseLite::NoiseType new_type );

  std::vector<float> generate2D( int width, int height );
  
 }

#include"FastNoiseLite.h"
#include<random>
#include<vector>
#include<iostream>

namespace Constants {
  constexpr float freq = 0.08f;
}

int main()
{


  FastNoiseLite noise;
  noise.SetSeed( 5434345 );
  noise.SetFrequency( Constants::freq );
  noise.SetNoiseType( FastNoiseLite::NoiseType_OpenSimplex2 );

  int width = 53;
  int height = 30;

  std::vector<float> noiseData( width * height );

  int index = 0;
  for ( int y = 0; y < height; ++y )
  {
    for ( int x = 0; x < width; ++x )
    {
      noiseData[index++] = noise.GetNoise((float)x, (float)y);
    }
  }

  for ( int y = 0; y < height; ++y )
  {
    for ( int x = 0; x < width; ++x )
    {

      float noiseValue = noiseData[y * width + x];
      if ( noiseValue < 0 )
      {
        std::cout << '*' << ' ';
      } else {
        std::cout << '^' << ' ';
      }
      
    }
    std::cout << '\n';
  }
  return 0;
}

#include"utils/noise_gen.h"

namespace Noise {

  static FastNoiseLite noise;

  void seedNoise( int seed ) 
  {
    noise.SetSeed( seed );
  }

  void freq( float new_freq )
  {
    noise.SetFrequency( new_freq );
  }

  void noiseType( FastNoiseLite::NoiseType new_type )
  {
    noise.SetNoiseType( new_type );
  }

  std::vector<float> generate2D( int width, int height )
  {
    std::vector<float> noiseData( static_cast<size_t>(width * height) );
    std::size_t index = 0;
    for ( int y = 0; y < height; ++y )
    {
      for ( int x = 0; x < width; ++x )
      {
        noiseData[index++] = noise.GetNoise(static_cast<float>(x), static_cast<float>(y));
      }
    }
    return noiseData;
  }

}


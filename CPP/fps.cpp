#include<chrono>
#include<iostream>

int main()
{
  double targetFps = 1.0;
  auto frameDuration = std::chrono::duration<double, std::milli>( 1000.0 / targetFps );
  int frames{};

  auto lastTime = std::chrono::steady_clock::now();
  while ( true )
  {

    ++frames;
    if (std::chrono::steady_clock::now() > lastTime + frameDuration)
    { 
      lastTime = std::chrono::steady_clock::now();
      std::cout << frames << '\n';
      frames = 0;
    }

  }
  return 0;
}

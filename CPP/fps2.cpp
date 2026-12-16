#include<chrono>
#include<thread>
#include<iostream>

int main()
{
  double targetFps = 30.0;
  auto frameDuration = std::chrono::duration<double, std::milli>( 1000.0 / targetFps );

  double ticks = 0;

  auto lastTime = std::chrono::steady_clock::now();
  while ( true )
  {
    if (std::chrono::steady_clock::now() > (lastTime + frameDuration))
    {
      std::cout << "FRAME!\n";
      ++ticks;
      lastTime = std::chrono::steady_clock::now();
      if (ticks >= targetFps)
      {
        break;
      }
    }
    else 
    {
       std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
  }

  std::cout << ticks << std::endl;
  return 0;

}
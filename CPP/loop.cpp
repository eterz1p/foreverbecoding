#include<iostream>
#include<vector>

struct FPoint
{
  float x;
  float y;
};

void PrintPoint( const FPoint& point )
{
  std::cout << "X value: " << point.x << " Y value: " << point.y << '\n';
}

int main()
{

  std::vector<FPoint> positions;
  positions.reserve( 100 );

  for ( int posX = 0; posX < 10; ++posX )
  {
    for ( int posY = 0; posY < 10; ++posY )
    {
      positions.emplace_back(static_cast<float>(posX * 16), static_cast<float>(posY * 16));
    } 
  }

  for ( int pt = 0; pt < positions.size(); ++pt )
  {
    PrintPoint(positions[pt]);
  } 



}

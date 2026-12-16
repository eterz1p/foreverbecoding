#include<iostream>
#include<vector>
#include<cassert>
#include<utility>

template <typename T>
std::pair<std::size_t, std::size_t> minMaxIndecies( const std::vector<T>& vec )
{
  if ( vec.size() == 0 )
  {
    throw std::invalid_argument("Vec cannot be empty!");
  }

  std::size_t min_idx{ 0 };
  std::size_t max_idx{ 0 };

  for ( std::size_t idx { 0 }; idx < vec.size(); ++idx )
  {
    if ( vec[min_idx] > vec[idx] ) { min_idx = idx; }
    if ( vec[max_idx] < vec[idx] ) { max_idx = idx; }
  }
  return { min_idx, max_idx };
}


int main()
{
  std::vector v1 { 3, 8, 2, 5, 7, 8, 3 };
  std::vector v2 { 5.5, 2.7, 3.3, 7.6, 1.2, 8.8, 6.6 };

  auto pair = minMaxIndecies( v1 );
  auto paird = minMaxIndecies( v2 );
  std::cout << pair.first << ' ' << pair.second << '\n';
  std::cout << paird.first << ' ' << paird.second << '\n';

  return 0;
}
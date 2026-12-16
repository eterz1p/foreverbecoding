#include <stdio.h>


void gridGetPositions(unsigned int width, unsigned int height, unsigned int depth, float spacing, float gap)
{
  int lines = 0;
  for (int i = 0; i < width; i++)
    for (int j = 0; j < height; j++)
      for (int k = 0; k < depth; k++) {
        printf("X: %f Y: %f Z: %f\n", i*(spacing + gap), j*(spacing + gap) ,k*(spacing + gap));
        lines++;
      }
  
  printf("LINES: %d\n", lines);
  fflush(stdout);
}


int main(void)
{
 // for (int i = 0; i < 100; i++) {
  //  int x = i % 10;
  //  int z = i / 10;
//
 //   printf("X: %d Z: %d\n", x, z);
//  }
  
  
  gridGetPositions(0, 10, 10, 1.0f, 0.2f);

  return 0;
}


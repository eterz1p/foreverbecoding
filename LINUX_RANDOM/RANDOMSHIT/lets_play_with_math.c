#include <stdio.h>


typedef float vec4[4];
typedef vec4 mat4x4[4];

int main(void)
{
  vec4 my_vec;
 
  int i, j;
  for (i=0;i<4;i++)
    printf("%f", my_vec[i]);

  return 0;
}

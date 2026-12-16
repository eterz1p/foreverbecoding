#include <stdio.h>

#define ADD(x, y) ((x) + (y))  // this shit if safer that way xD;
 

#define LOOP_RANGEV2(start, end)                           \
        for (int i = start; i < end; i++)                  \
          printf("LOOPING... %d\n", i + 1 == end ? i + 1 : i ); \

#define PREFIX(var) my_##var

int main(void)
{
  LOOP_RANGEV2(23, 100);
  
  int PREFIX(xd) = 10;

  printf("%d", my_xd);

  return 0;
}

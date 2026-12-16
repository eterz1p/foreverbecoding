#include <stdio.h>

int main(void)
{
  int x = 10;

  int array[x];

  for (int i = 0; i < x; i++)
  {
    printf("%d", array[i]);
  }

  return 0;
}

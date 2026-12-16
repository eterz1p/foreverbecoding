#include "foo.h"

#include <stdio.h>

int main(void)
{
  for (size_t i = 0; i < ARRAY_SIZE; i++)
  {
    printf("%d", array[i]);
  }
  printf("%zu", sizeof(long));
  return 0;
}


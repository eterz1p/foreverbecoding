#include <stdio.h>

#define ARRAY_LEN(x) (sizeof(x) / sizeof(x[0]))

int main(void)
{
  int array[100] = {0};
  printf("%zu", ARRAY_LEN(array));
  return 0;
}

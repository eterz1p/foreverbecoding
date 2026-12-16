#include <stdarg.h>
#include <stdio.h>

int total_args(int count, ...)
{
  int total = 0;

  va_list va;
  va_start(va, count);
  
  for (int i = 0; i < count; i++)
  {
    int value = va_arg(va, int);
    total += value;
  }

  va_end(va);

  return total;
}

int main(void)
{
  int total = total_args(7, 1, 1, 1, 1, 1, 1, 1);
  printf("Total of args is: %d", total);

  return 0;
}

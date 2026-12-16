#include <stdio.h>

struct some {
  char* name;
  int price;
  float cos;
};

int main(void)
{
  struct some cos = { "hehe", 125, 456.00 };
  return 0;
}

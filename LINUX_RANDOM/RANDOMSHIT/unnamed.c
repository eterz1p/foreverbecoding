#include <stdio.h>


void add_result(int a, int b)
{
  printf("%d", (a + b));
}

int main(int argc, char *argv[])
{
  add_result((int){4}, (int){6});  
  return 0;
}

#include <stdio.h>

union my_union {
    int a, b, c, d, e, f;
    float g, h;
    char i, j, k, l;
};


struct my_struct {
    int a, b, c, d, e, f;
    float g, h;
    char i, j, k, l;
};

int main(void)
{
  struct my_struct my_struct;
  union my_union my_union;
  
  my_union.e = 2434254;

  printf("%d\n", my_union.i);

  printf("size of struct: %zu, size of union: %zu\n", sizeof(my_struct), sizeof(my_union));
  return 0;
}

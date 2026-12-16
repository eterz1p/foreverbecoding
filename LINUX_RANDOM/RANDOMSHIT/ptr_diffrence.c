#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>

// int val = 42;
// long lval = 42L;
// size_t sval = 42;
// ptrdiff_t pval = 42;

// printf("%d", val);    // int
// printf("%ld", lval);  // long  
// printf("%zu", sval);  // size_t (unsigned)
// printf("%td", pval);  // ptrdiff_t (signed)

void hello(void)
{
  printf("HELLO\n");
}


int add(int a, int b)
{
  return a + b;
}

int mult(int a, int b)
{
  return a * b;
}

void print_result(int (*math_func)(int, int), int a, int b)
{
  int result = math_func(a, b);
  printf("RESULT: %d\n", result);
}

void func_variadic(int a, ...)
{
  printf("%d", a);
}


int main(void)
{
  int array[100];

  int* one = array + 40;
  int* two = array + 60;

  ptrdiff_t dif = two - one;

  printf("%td", dif);
  
  void (*func_ptr)(void);

  func_ptr = hello;

  func_ptr();
  (*********************************func_ptr)(); // FUCKING C XD

  print_result(add, 10, 10);

  print_result(mult, 10, 10);


  func_variadic(4, 4, 34, 234, 342, 2342 ,"asd", "asfas");

  return 0;
}




#include <stdio.h>

void ptr_test(int* p)
{
  printf(" IN FUNCTION address of p is: %p [ADDRES OF A PTR %p]\n", p, &p);
}

void int_test(int x)
{
  printf("in function address of int is: %p\n", &x);
}


int main(void)
  {
    int x = 5;
    int *p;

    p = &x;

    printf("size of int: %zu     size of int*: %zu\n", sizeof(x), sizeof(p));

    
    printf(" IN main address of p is: %p [ADDRESS OF A POINTER %p]\n", p, &p);

    ptr_test(p);

    
  printf("in main address of int is: %p\n", &x);

  int_test(x);

  printf("%zu\n",sizeof (double));

  double array[1000000];

  for (int i = 0; i < 1000000;i++)
  {
    double t = 10.0;
    printf("index %d\n", i);
    array[i] = t;
  }

  printf("%zu\n", sizeof(array));



    return 0;
  }

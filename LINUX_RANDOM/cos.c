#include <stdio.h>

// Passing as a pointer to the first element
void times2(int *a, int len)
{
    for (int i = 0; i < len; i++)
        printf("%d\n", a[i] * 2);
}

// Same thing, but using array notation
void times3(int a[], int len)
{
    for (int i = 0; i < len; i++)
        printf("%d\n", a[i] * 3);
}

// Same thing, but using array notation with size
void times4(int a[1], int len)
{
    for (int i = 0; i < len; i++)
        printf("%d\n", a[i] * 4);
}

void multidimensional(int a[][5], size_t dims)
{
  for (int i = 0; i < dims; i++)
  {
    for (int j = 0; j < dims; j++)
    {
      a[i][j]++;
    }
  }
}

void print_multidimensional(int a[][5], size_t dims)
{
  for (int i = 0; i < dims; i++)
  {
    for (int j = 0; j < dims; j++)
    {
      printf("%d", a[i][j]);
    }
    putchar('\n');
  }
}


int main(void)
{
    int x[5] = {11, 22, 33, 44, 55};
    

    int array[5][5] = {0};

    print_multidimensional(array, 5);
    multidimensional(array, 5);
    print_multidimensional(array, 5);
    putchar('\n');

    times2(&x[0], 5);
    putchar('\n');
    times3(x, 5);
    putchar('\n');
    times4(x, 5);
}

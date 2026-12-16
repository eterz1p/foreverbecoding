#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_matrix(char m[][10], size_t dims)
{
  for (int i = 0; i < dims; i++)
  {
    for (int j = 0; j < dims; j++)
    {
      printf("%d ", m[i][j]);
    }
    putchar('\n');
  }
}

void increment_matrix(char m[][10], size_t dims)
{
  for (int i = 0; i < dims; i++)
  {
    for (int j = 0; j < dims; j++)
    {
      m[i][j]++;
    }
  }
}

int main(void)
{
  char matrix[10][10] = {0};
  print_matrix(matrix, 10); 


  char copy[10][10];

  printf("%zu", sizeof(matrix));
  fflush(stdout);

  memcpy(copy, matrix, sizeof(matrix)); 
  
  increment_matrix(matrix, 10);
  print_matrix(copy, 10);

  print_matrix(matrix, 10);
  return 0;
}

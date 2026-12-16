#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARRAY_LENGTH 100

int main(void)
{
  int* my_array = malloc(sizeof(int) * ARRAY_LENGTH);
  
  memset(my_array, 0, sizeof(int) * ARRAY_LENGTH);

  for (int i = 0; i < ARRAY_LENGTH; i++)
  {
    my_array[i] = i;
  }


  for (int i = 0; i < ARRAY_LENGTH; i++)
  {
    printf("%d \n", my_array[i]);
  }
  
  printf("%p\n", my_array);

  int* tmp = realloc(my_array, sizeof(int) * ARRAY_LENGTH * 2);
  if (tmp == NULL)
  {
    printf("Realloc failed!\n");
    return 1;
  }
  else
  {
    my_array = tmp;
  }

  printf("%p\n", my_array);




  return 0;
}

#include <stdio.h>



int main(void)
{

back:

  printf("One!\n");
  printf("Two!\n");

  goto here;

  printf("Three!\n");

here:

  printf("Four!\n");

  goto back;

  return 0;
}

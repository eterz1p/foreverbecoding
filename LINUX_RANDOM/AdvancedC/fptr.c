#include <stdio.h>

void moja_funkcja(void)
{
  printf("HEHEH PTR\n");
}


int main(void)
{
  void (*helo)(void) = moja_funkcja;


  return 0;
}

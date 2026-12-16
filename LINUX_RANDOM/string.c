#include <stdio.h>

int main(void)
{
  char* s = "Don't modify me pls!\n"; // i shoudl use const char* here really
  char sa[] = "You can modify me, i live on the stack!\n";


  sa[1] = 'C';

  printf("%s", sa);


  

  return 0;
}
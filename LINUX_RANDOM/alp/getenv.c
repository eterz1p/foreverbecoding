#include <stdio.h>

extern char** environ;

int main(void)
{
  char** var;
  var = environ;
  while ( *var != NULL ) {
    printf("env variable: %s\n", *var++);
  } 
  return 1;
}

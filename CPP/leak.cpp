#include<stdlib.h>
#include<stdio.h>
/*
* A classic example of a
* memory leak in C program.
* mdether7 29.07.2025
*/
void mem_leak()
{
  int* nums = (int*)malloc(10 * sizeof(int)); // <- allocate memory
  nums = NULL; // <- sets pointer to null, the ability to free lost forever.
  
  int leaked_space = 10 * sizeof(int);
  printf("Leaked %d bytes.\n", leaked_space);
}

int main(int argc, char* argv[])
{
  mem_leak();
  return 0;
}

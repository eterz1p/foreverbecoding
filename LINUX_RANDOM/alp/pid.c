#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>

int main(void)
{

  printf("This is my pid %d", (int) getpid());
  printf("This is my parent process id %d", (int)getppid());

  return 0;
}

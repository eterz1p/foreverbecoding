#include <stdio.h>
#include <unistd.h>

/* Clone the calling process, creating an exact copy.
   Return -1 for errors, 0 to the new process,
   and the process ID of the new process to the old process.  */

int main(void)
{
  int x = 10;
  int result;
  if (result = fork()) {
    /* old process (parent) fork returns childs process ID */
    printf("%d", result);
    sleep(1);
    x+= 10;
    printf("parent! %d\n", x);
  } else {
    x += 1000;
    pid_t childid = getpid();
    printf("CHILDS ID = %d\n", childid);
    printf("CHILD %d\n", x);
    /* new process (child) fork returns 0 for child */
    printf("zero\n");
  }
  return 0;
}

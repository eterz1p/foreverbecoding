#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>

int main(void)
{
  pid_t child_id;

  printf("This is parent with ID: %d\n", (int)getpid());

  child_id = fork();
  if (child_id != 0) {
    printf("[P]This is a parent process with id %d\n", (int)getpid());
    printf("[P]Child has a process id of: %d\n", (int)child_id);
    printf("[P] My parent process id is %d\n", (int)getppid());
  } else { /* child id == 0 */
    printf("[C]Im the child process with id: %d\n", (int)getpid());
    printf("[C]My parent process id is: %d\n", (int)getppid());
  }


  return 0;
}

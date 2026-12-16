#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void)
{

  pid_t child_process;

  char* arg_list[] = { "b", NULL};
  int stat_loc;

  child_process = fork();
  if (child_process == -1) {
    printf("Failed to fork!");
    return 1;
  }

  else if ( child_process == 0 ) {
    execl("gen", NULL);
    printf("Hello im the child!\n");
  }

  else {
    while (1) {
      wait(&stat_loc);
      if (WIFSIGNALED(stat_loc)) {
        printf ("EXITED NORMALLY!");
      }
        sleep(1);
       printf("Hello im the parent! %d\n", stat_loc);
       break;
    }
  }

  return 0;
}

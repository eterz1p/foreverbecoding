#include <stdio.h>

int main(void)
{
  FILE* fd;

  fd = fopen("scan_me.txt", "r");
  if (!fd) {
    perror("fopen");
    return 1;
  }
  

  char buffer[1024];
  int i;
  float f;

  fgets(buffer, sizeof(buffer), fd);

  printf("%s\n", buffer);

  // while ( fscanf(fd, s, &i, &f) != 0) {
  //     printf("NAME: %s, %d, %f", s, i , f);
  // }

  
  fclose(fd);

  return 0;
}

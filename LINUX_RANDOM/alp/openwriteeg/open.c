#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
  int fd = open("mojfajltosajl", O_RDONLY);
  if ( fd < 0 ) {
    perror("open");
    return 1;
  } 

  char* file_data;
  size_t lenght; 
  read(fd, &lenght, sizeof(lenght));

  printf("File data lenght! %d", lenght);

  file_data = malloc(lenght);
  read(fd, file_data, lenght);

  printf("%s", file_data);

  free(file_data);
  close(fd);

  return 0;
}

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>



int main(void)
{
  char buffer[] = "hello, mordo! musze to zapisac w jakims dziwnym fajlu!";

  size_t length = sizeof(buffer);

  mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH; 
  int fd = open("mojfajltosajl", O_CREAT | O_RDWR, mode);
  if ( fd < 0 ) {
    perror("open");
    return 1;
  }

  write(fd ,&length, sizeof(length));
  write(fd, buffer, sizeof(buffer));

  close(fd);

  return 0;
}

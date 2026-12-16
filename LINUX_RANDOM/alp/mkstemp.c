#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

typedef int temp_file_handle;

temp_file_handle write_temp_file(char* buffer, size_t length)
{
  char temp_filename[] = "/tmp/temp_file.XXXXXX";

  int fd = mkstemp(temp_filename);

  unlink(temp_filename);

  write(fd, &length, sizeof(length));

  write(fd, buffer, length);

  return fd;
}


char* read_temp_file(temp_file_handle temp_file, size_t* length)
{
  char* buffer;
  int fd = temp_file;

  lseek(fd, 0, SEEK_SET);

  read(fd, length, sizeof(*length));

  buffer = malloc(*length);

  read(fd, buffer, *length);

  close(fd); /* makes the temporary file go away */

  return buffer;
}

int main(int argc, char *argv[])
{
  char write_this[] = "abcdefghijk!";
  temp_file_handle tfd = write_temp_file(write_this, sizeof(write_this));
  char* data;
  size_t size;
  data = read_temp_file(tfd, &size);

  printf("%s", data);

  free(data);

  return 0;
}

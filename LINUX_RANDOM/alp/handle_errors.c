#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <assert.h>

char* read_from_file(const char* filename, size_t length)
{
  char* buffer;
  int error_value;
  int fd;

  fd = open(filename, O_RDONLY);
  if ( fd == -1 ) {
    error_value = errno;
    fprintf(stderr, "Error! %s", strerror(error_value));
    return NULL;
  }

  buffer = malloc(length);
  if (!buffer) {
    close(fd);
    error_value = errno;
    fprintf(stderr, "Error! %s", strerror(error_value));
    return NULL;
  }

  int bytes_read = read(fd, buffer, length);
  if ( bytes_read == -1 ) {
    error_value = errno;
    free(buffer);
    close(fd);
    fprintf(stderr, "Error! %s", strerror(error_value));
    return NULL;
  }
  
  assert(bytes_read == length);
  
  close(fd);
  return buffer;

}

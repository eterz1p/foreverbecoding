#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char* argv[])
{
  struct addrinfo hints;
  struct addrinfo* result;
  int status;

  if (argc != 2) {
    fprintf(stderr, "Invalid use!\n");
    return 1;
  }

  memset(&hints, 0, sizeof(hints));
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;

  if ((status = getaddrinfo(argv[1], NULL, &hints, &result)) != 0) {
    fprintf(stderr, "GAI error: %s\n", gai_strerror(status));
    return 1;
  }

  int socket_status;
  if ((socket_status = socket(result->ai_family, result->ai_socktype, result->ai_protocol)) == -1) {
    printf("an error: %s\n", strerror(errno));
    return 1;
    /* use strerror if you want better formatting and use perror("helo") for quick lableled error! */
  }

  printf("All went well up to this point!\n\n");
  close(socket_status);
  freeaddrinfo(result);
  return 0;
}
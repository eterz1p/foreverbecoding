#define _POSIX_C_SOURCE 200112L
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#include <stdio.h>
#include <string.h>

int main(void)
{
  int status;
  struct addrinfo hints;
  struct addrinfo* servinfo;
  
  memset(&hints, 0, sizeof(hints)); // zero out the sturct to make sure its empty
  hints.ai_family = AF_UNSPEC; // dont care if IPv4 or IPv6.
                                /* set the flag to AF_INET or AF_INTE6 if you want to specify the protocol*/
  hints.ai_socktype = SOCK_STREAM; // TCP stream sockets
  hints.ai_flags = AI_PASSIVE; // fill in my ip for me

  if ((status = getaddrinfo(NULL, "3490", &hints, &servinfo)) != 0) {
    fprintf(stderr, "GAI error: %s\n", gai_strerror(status));
    return 1;
  }

  // DO SOME WORK ON WHAT EXACTLY, WHAT THIS CODE ACHIVED?

  freeaddrinfo(servinfo);
  return 0;
}

#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(void)
{
  struct addrinfo hints;
  struct addrinfo* res;
  int socket_fd;

  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  int result = getaddrinfo("127.0.0.1", "8080", &hints, &res);
  if (result != 0) {
    perror("Get addr addrinfo");
    return 1;
  }

  

  if (socket_fd < 0) {
    perror("Socket");
    return 1;
  }
  
  int connect_result;
  connect_result = connect(socket_fd, res->ai_addr, res->ai_addrlen);
  if (connect_result < 0 ) {
    perror("connect");
    return 1;
  } 

  char buf[1024];
  memset(buf, 0, sizeof(buf));
  ssize_t r = read(socket_fd, buf, sizeof(buf));
  if (r < 0) { 
    perror("read"); 
  }
  printf("Message from the server: %s", buf);

  freeaddrinfo(res);
  close(socket_fd);
  return 0;
}

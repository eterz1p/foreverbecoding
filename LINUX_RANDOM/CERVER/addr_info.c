#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h> // inet_ntop.
#include <string.h>
#include <assert.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h> // itoa.
#include <errno.h>
#include <stdio.h>

#define UNUSED(var) (void)var

int get_info_about_host(const char* node, const char* service)
{
    int err;
    struct addrinfo hints;
    struct addrinfo *servinfo, *pointer;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC; // dont care if IPv4 or IPv6.
    hints.ai_socktype = 0; // Dont care SOCK_STREAM, SOCK_DGRAM
    hints.ai_flags = 0;

    err = getaddrinfo(node, service, &hints, &servinfo);
    if (err != 0) {
        fprintf(stderr, "Failed to get addr info: %s\n", gai_strerror(err));
        return 1;
    }

    assert(servinfo != NULL && "Null already?"); 

    pointer = servinfo; 
    while (pointer != NULL) {

        if (pointer->ai_family == AF_INET) {
            printf("[INET]");
            struct sockaddr_in* addr = (struct sockaddr_in*)pointer->ai_addr;
            char buffer[256];
            printf("[%s:", inet_ntop(AF_INET, &(addr->sin_addr) ,buffer, 256));
            printf("%d]\n", ntohs(addr->sin_port));
            
        } 
        else if (pointer->ai_family == AF_INET6)
        {
            printf("[INET_6]");
            struct sockaddr_in6* addr = (struct sockaddr_in6*)pointer->ai_addr;
            char buffer[256];
            printf("[%s:", inet_ntop(AF_INET6, &(addr->sin6_addr) ,buffer, 256));
            printf("%d]\n", ntohs(addr->sin6_port));
        }
        else
        {
            printf("[Address Family not handled!]");
        }

        pointer = pointer->ai_next;
    } 

    freeaddrinfo(servinfo);  

    return 0;

}   

int cerver_run(uint16_t port)
{
    int err;
    struct addrinfo hints;
    struct addrinfo *servinfo, *pointer;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC; // dont care if IPv4 or IPv6.
    hints.ai_socktype = SOCK_STREAM; // Dont care SOCK_STREAM, SOCK_DGRAM
    hints.ai_flags = AI_PASSIVE;
    
    return 0;
}

int main(int argc, char* argv[])
{
    UNUSED(argc);
    UNUSED(argv);
    
    char buf[256];
    gethostname(buf, sizeof(buf));
    printf("HOSTNAME:[%s]\n", buf);

    const char* node = "www.github.com"; 
    const char* service = "443";
    return get_info_about_host(node, service);
}



// 4. Which function for which thing (cheat sheet)
// IP addresses
//
// Binary → string → inet_ntop
//
// String → binary → inet_pton
//
// Ports
//
// Network → host → ntohs
//
// Host → network → htons
//
// 32-bit integers (e.g. IPv4 as uint32_t)
//
// Network → host → ntohl
//
// Host → network → htonl
//
// IPv4
//
// Address: sin_addr → inet_ntop
//
// Port: sin_port → ntohs
//
// IPv6
//
// Address: sin6_addr → inet_ntop
//
// Port: sin6_port → ntohs
//
// Same idea, same rules.
//
// struct sockaddr {
//     sa_family_t     sa_family;      /* Address family */
//     char            sa_data[];      /* Socket address */
// };

// struct addrinfo {
//       int              ai_flags;
//       int              ai_family;
//       int              ai_socktype;
//       int              ai_protocol;
//       socklen_t        ai_addrlen;
//       struct sockaddr *ai_addr;
//       char            *ai_canonname;
//       struct addrinfo *ai_next;
//   };



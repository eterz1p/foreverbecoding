/* Small C server */
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>

typedef struct {
    bool running;
    int socket;
    uint16_t port;
} Cerver;

#define log_error(...) do { fprintf(stderr, __VA_ARGS__); } while (0)

int cerver_init(Cerver* cerv, const char* port);
int cerver_run(Cerver* cerv);
void cerver_shutdown(Cerver* cerv);
void cerver_render_info(Cerver* cerv);
void cerver_log_client_info(struct sockaddr_storage* client_addr);

int main(int argc, char* argv[])
{
    if (argc != 2) {
        log_error("USAGE: %s port\n", argv[0]);
        return 1;
    }

    // TODO verify port corectness here maybe?

    Cerver cerv = {0};
    if (cerver_init(&cerv, argv[1])) {
        log_error("Server initialization failed!");
        return 1;
    } 

    cerver_run(&cerv);

    return 0;
}

const char* MOTD = "This is maine message of the day!";
const char* WELCOME_MSG = "Welcome on the server! (type /help)\n";
const char* INPUT_TAG = "> ";

int cerver_run(Cerver* cerv)
{
    if (listen(cerv->socket, SOMAXCONN) < 0) {
        int err = errno;
        log_error("Listen call failed! Errno: %s", strerror(err));
        return 1;
    }

    cerv->running = true;
    printf("[Server started listening on port: %d]\n", cerv->port);
    cerver_render_info(cerv);

    while (cerv->running) {

        struct sockaddr_storage client_addr;
        socklen_t addr_len = sizeof(client_addr);

        int client_fd = accept(cerv->socket, (struct sockaddr*)&client_addr, &addr_len);
        if (client_fd == -1) {
            if (errno == EINTR) continue; // retry
            log_error("Failed accepting client: %s", strerror(errno));
            continue;
        }
// if (bytes <= 0) {
//     if (bytes == 0) {
//         printf("Client disconnected\n");
//     } else {
//         perror("recv failed");
//     }
//     close(client_fd);
//     continue; // or break, depending on your loop
// }
        cerver_log_client_info(&client_addr);
        while (1) { 
            send(client_fd, WELCOME_MSG, strlen(WELCOME_MSG), 0);
            send(client_fd, INPUT_TAG, strlen(INPUT_TAG), 0);

            char buffer[1024];
            ssize_t bytes = recv(client_fd, buffer, sizeof(buffer), 0);
            buffer[bytes] = '\0';  // Add null terminator yourself
               
            printf("Received: '%s'\n", buffer); 
            fflush(stdout);

            if (strcmp("/help\n", buffer) == 0) {
                printf("TUTEJ");
                const char* help = "1. NIE PRZEKLINAJ\n";
                send(client_fd, help, strlen(help), 0);
            }
        } 
        // Close this client
        //close(client_fd);
        
        //cerv->running = false;
    }
    
    printf("[Server closing...]\n");
    close(cerv->socket);
    return 0;
}

void cerver_log_client_info(struct sockaddr_storage* client_addr)
{
    if (client_addr->ss_family == AF_INET) {
        struct sockaddr_in *addr = (struct sockaddr_in*)client_addr;
        char ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &addr->sin_addr, ip_str, sizeof(ip_str));
        uint16_t port = ntohs(addr->sin_port);
        
        printf("[Client connected: %s:%d]\n", ip_str, port);
    }
    else if (client_addr->ss_family == AF_INET6) {
        struct sockaddr_in6 *addr = (struct sockaddr_in6*)client_addr;
        char ip_str[INET6_ADDRSTRLEN];
        inet_ntop(AF_INET6, &addr->sin6_addr, ip_str, sizeof(ip_str));
        uint16_t port = ntohs(addr->sin6_port);
        
        printf("[Client connected: %s:%d]\n", ip_str, port);
    }
    else
    {
        printf("[Client connected: Address family not handled]");
    }
}



void cerver_render_info(Cerver* cerv)
{
    printf("[***SERVER INFO***]\n");
    printf("[RUNNING: %s]\n", cerv->running ? "TRUE" : "FALSE" ); 
    printf("[PORT %d]\n", cerv->port);
    printf("[SOCKET FD: %d]\n", cerv->socket);
    printf("[*****************]\n");
}

int cerver_init(Cerver* cerv, const char* port)
{
    struct addrinfo hints;
    struct addrinfo *info, *ptr_info;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;       // IPv4.
    hints.ai_socktype = SOCK_STREAM; // Dont care SOCK_STREAM, SOCK_DGRAM.
    hints.ai_flags = AI_PASSIVE;     // Will be used for hosting.
    
    int err;
    err = getaddrinfo(NULL, port, &hints, &info);
    if (err != 0) {
        log_error("Failed to get addr info: %s\n", gai_strerror(err));
        return 1;
    }

    int sockfd = -1;
    for (ptr_info = info; ptr_info != NULL; ptr_info = ptr_info->ai_next) {

        sockfd = socket(ptr_info->ai_family, ptr_info->ai_socktype, ptr_info->ai_protocol);
        if (sockfd == -1) continue;
            
        int opt = 1;
        if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
            log_error("Failed to set socket options: %s\n", strerror(errno));
        }
        
        if (bind(sockfd, ptr_info->ai_addr, ptr_info->ai_addrlen) == 0) {
            break; // bind successful.
        }

        close(sockfd);
        sockfd = -1;
    }

    if (sockfd == -1) {
        log_error("Failed binding to a socket!\n");
        freeaddrinfo(info);
        return 1;
    }

    cerv->socket = sockfd;
    cerv->port = atoi(port);

    freeaddrinfo(info);  
    return 0;
}

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <poll.h>
#include <errno.h>

#include "http.h"

#define MAX_PENDING 5
#define BUFF_SIZE 128
#define MESSAGE_PREALLOCATED_SIZE 2048


bool is_number(const char* str)
{
    for (size_t i = 0; i < strlen(str); i++)
    {
        if (str[i] < '0' || str[i] > '9') return false;
    }

    return true;
}

struct Socket
{
    int fd;
    struct sockaddr_in addr;
};

void handle_connection(struct Socket* sock)
{
    char buffer[BUFF_SIZE];
    size_t packet_size;
    
    char* message = (char*) malloc(MESSAGE_PREALLOCATED_SIZE);
    memset(message, 0, MESSAGE_PREALLOCATED_SIZE);
    size_t message_cap = MESSAGE_PREALLOCATED_SIZE;
    //size_t message_len = 0;
    if (message == NULL)
    {
        fprintf(stderr, "Failed to allocate memory for reading message");
        send(sock->fd, "HTTP/1.1 404 Not Found\r\nServer: my_experiment\r\n", 47, 0);
        close(sock->fd);
        return;
    }

    // read in data
    bool loop = true;
    while (loop)
    {
        memset(buffer, 0, BUFF_SIZE);
        if ((packet_size = recv(sock->fd, buffer, BUFF_SIZE, 0)) < 0)
        {
            fprintf(stderr, "Failed to read from connection %s\n", inet_ntoa(sock->addr.sin_addr));
            close(sock->fd);
            return;
        }

        // append as necessary
        if (message_cap <= strlen(message) + packet_size)
        {
            message_cap *= 2;
            char* temp = message;
            message = (char*) malloc(message_cap);
            memset(message, 0, message_cap);
            memcpy(message, temp, strlen(temp));
            free(temp);
        }

        printf(buffer);
        strcat(message, buffer);
        
        if (packet_size < BUFF_SIZE && strcmp(&message[strlen(message)-4], "\r\n\r\n") == 0)
        {
            loop = false;
        }
    }

    // process message
    printf("Recieved:\n%s\n", message);

    char* response = process_http(message);
    if(send(sock->fd, response, strlen(response), 0) != strlen(response))
    {
        fprintf(stderr, "Failed to send response");
    }


    printf("\nEnd of message. Closing connection %s\n", inet_ntoa(sock->addr.sin_addr));
    close(sock->fd);
}


int main(int argc, char** argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <port number>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (!is_number(argv[1]))
    {
        fprintf(stderr, "Port number argument is not a number\n");
        return EXIT_FAILURE;
    }

    unsigned short port = atoi(argv[1]);
    if (port < 1024)
    {
        fprintf(stderr, "Port number is not in user available ports\n");
        return EXIT_FAILURE;
    }

    struct Socket pub_sock;

    if ((pub_sock.fd = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP)) < 0)
    {
        fprintf(stderr, "Failed to create public socket\n");
        return EXIT_FAILURE;
    }

    memset(&pub_sock.addr, 0, sizeof(pub_sock.addr)); // zero out structure
    pub_sock.addr.sin_family = AF_INET;
    pub_sock.addr.sin_addr.s_addr = htonl(INADDR_ANY);
    pub_sock.addr.sin_port = htons(port);

    if (bind(pub_sock.fd, (struct sockaddr*) &pub_sock.addr, sizeof(pub_sock.addr)) < 0)
    {
        fprintf(stderr, "Error binding socket to port\n");
        return EXIT_FAILURE;
    }

    if (listen(pub_sock.fd, MAX_PENDING) < 0)
    {
        fprintf(stderr, "Error opening public socket\n");
        return EXIT_FAILURE;
    }

    printf("Listening on socket: %i\n", port);

    struct Socket sock;
    unsigned int addr_len;
    
    bool loop = true;
    while (loop)
    {
        addr_len = sizeof(sock.addr);
        if ((sock.fd = accept(pub_sock.fd, (struct sockaddr*) &sock.addr, &addr_len)) < 0)
        {
            fprintf(stderr, "Failed to accept connection\n");
            return EXIT_FAILURE;
        }
        printf("Connection from %s\n", inet_ntoa(sock.addr.sin_addr));

        handle_connection(&sock);
    }

    close (pub_sock.fd);

}

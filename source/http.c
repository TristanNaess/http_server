#include "http.h"

#include <unistd.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <stdio.h>
#include <string.h>

#define BUFF_SIZE 256

/*
requests are stuctured
<method> <target> <protocol>
<name>: <data>
<name>: <data>
...
\r\n
<body>
\r\n
*/


char* method_to_string(int m)
{
    if (m == GET) return "GET";
    if (m == HEAD) return "HEAD";
    if (m == POST) return "POST";
    if (m == PUT) return "PUT";
    if (m == DELETE) return "DELETE";
    if (m == CONNECT) return "CONNECT";
    if (m == OPTIONS) return "OPTIONS";
    if (m == TRACE) return "TRACE";
    if (m == PATCH) return "PATCH";
    return "UNKNOWN";
}


void handle_connection(int fd)
{
    char buffer[BUFF_SIZE];
    size_t read_len;
    
    struct http_request request;


    char* message = (char*) malloc(BUFF_SIZE);
    memset(message, 0, BUFF_SIZE * sizeof(char));
    char* header;
    size_t message_cap = BUFF_SIZE;
    if (message == NULL) 
    {
        fprintf(stderr, "Failed to allocate memory to read message\n");
        send(fd, "HTTP/1.1 508 Failed to allocate memory to process request\r\nServer: my_experiment\r\n", 82, 0);
        close(fd);
        return;
    }

    // read header
    bool loop = true;
    while (loop)
    {
        memset(buffer, 0, BUFF_SIZE * sizeof(char));
        if ((read_len = recv(fd, buffer, BUFF_SIZE - 1, 0)) < 0) // -1 for null terminator
        {
            fprintf(stderr, "Failed to read from connection\n");
            send(fd, "HTTP/1.1 500 Failed to read message\r\nServer: my_experiment\r\n", 60, 0);
            close(fd);
            return;
        }

        if (strlen(message) + read_len > message_cap - 1)
        {
            message_cap *= 2;
            message = realloc(message, message_cap);
        }
        strcat(message, buffer);
        char* end;
        if ((end = strstr(message, "\r\n\r\n")) != NULL)
        {
            header = (char*) malloc(end - message + 1);
            strncpy(header, message, end - message);
            loop = false;
            continue;
        }
    }

    printf("Header:\n%s\n", header);

    // read header data into struct
    char* line_tok = strtok(header, "\r\n");
    char* field_tok = strtok(line_tok, " ");

    if (strcmp(header, "GET") == 0) request.method = GET;
    else if (strcmp(header, "HEAD") == 0) request.method = HEAD;
    else if (strcmp(header, "POST") == 0) request.method = POST;
    else if (strcmp(header, "PUT") == 0) request.method = PUT;
    else if (strcmp(header, "DELETE") == 0) request.method = DELETE;
    else if (strcmp(header, "CONNECT") == 0) request.method = CONNECT;
    else if (strcmp(header, "OPTIONS") == 0) request.method = OPTIONS;
    else if (strcmp(header, "TRACE") == 0) request.method = TRACE;
    else if (strcmp(header, "PATCH") == 0) request.method = PATCH;
    else
    {
        fprintf(stderr, "Unknown HTTP Method\n");
        send(fd, "HTTP/1.1 400 Invalid HTTP method\r\nServer: my_experiment\r\n", 57, 0);
        close(fd);
        return;
    }

    field_tok = strtok(NULL, " ");
    request.target = (char*) malloc(strlen(field_tok) + 1);
    strcpy(request.target, field_tok);
    field_tok = strtok(NULL, " ");
    request.protocol = (char*) malloc(strlen(field_tok) + 1);
    strcpy(request.protocol, field_tok);
   
    printf("%s %s %s\n", method_to_string(request.method), request.target, request.protocol);

    // read other header fields into assoc_array
    
    char* dummy_response = "HTTP/1.1 200 OK\r\nServer: my_experiment\r\nContent-Length: 14\r\nContent-Type: text/plain\r\n\r\nHello World!\r\n";

    send(fd, dummy_response, strlen(dummy_response), 0);
    close(fd);
}

char* process_http(char* request)
{
    char* dummy_response = "HTTP/1.1 200 OK\r\nServer: my_experiment\r\nContent-Length: 14\r\nContent-Type: text/plain\r\n\r\nHello World!\r\n";
    char* response = (char*) malloc(strlen(dummy_response)+1);
    strcpy(response, dummy_response);
    return response;
}

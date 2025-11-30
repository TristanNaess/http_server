#include "http.h"

#include <stdlib.h>
#include <sys/socket.h>
#include <stdio.h>

#define BUFF_SIZE 128

enum http_method
{
    GET,
    HEAD,
    POST,
    PUT,
    DELETE,
    CONNECT,
    OPTIONS,
    TRACE,
    PATCH
};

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

struct http_request
{
    enum http_method method;

    char* target;
    char* protocol;
    

};

/*
int handle_connection(int fd)
{
    char* buffer[BUFF_SIZE];
    size_t read_len;

    
    char* dummy_response = "HTTP/1.1 200 OK\r\nServer: my_experiment\r\nContent-Length: 14\r\nContent-Type: text/plain\r\n\r\nHello World!\r\n";

    send(fd, dummy_response, strlen(dummy_response), 0);
    close(fd);
}
*/

char* process_http(char* request)
{
    char* dummy_response = "HTTP/1.1 200 OK\r\nServer: my_experiment\r\nContent-Length: 14\r\nContent-Type: text/plain\r\n\r\nHello World!\r\n";
    char* response = (char*) malloc(strlen(dummy_response)+1);
    strcpy(response, dummy_response);
    return response;
}

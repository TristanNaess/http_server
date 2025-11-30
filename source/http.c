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

void handle_connection(int fd)
{
    char* buffer[BUFF_SIZE];
    size_t read_len;

    
}

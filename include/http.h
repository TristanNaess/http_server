#ifndef HTTP_H
#define HTTP_H

#include "assoc_array.h"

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

char* method_to_string(int m);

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

    struct assoc_array headers;
    char* data;
};    


void handle_connection(int fd);

char* process_http(char* message);

#endif

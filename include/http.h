#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

typedef struct {
    char method[16];
    char path[256];
    char version[16];
} http_request;

int parse_request(const char* buf, http_request* req);
void send_response(int fd, int code, const char* mime,
    const char* body, size_t len);
void send_error(int fd, int code);

#endif
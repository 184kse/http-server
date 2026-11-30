#include <stdio.h>
#include <unistd.h>
#include "http.h"

static const char* status_text(int code)
{
    switch (code) {
    case 200: return "OK";
    case 400: return "Bad Request";
    case 403: return "Forbidden";
    case 404: return "Not Found";
    case 405: return "Method Not Allowed";
    default:  return "Internal Server Error";
    }
}

static int write_all(int fd, const char* buf, size_t len)
{
    size_t sent = 0;
    while (sent < len) {
        ssize_t n = write(fd, buf + sent, len - sent);
        if (n <= 0)
            return -1;
        sent += n;
    }
    return 0;
}

int parse_request(const char* buf, http_request* req)
{
    if (sscanf(buf, "%s %s %s", req->method, req->path, req->version) != 3)
        return -1;
    return 0;
}

void send_response(int fd, int code, const char* mime,
    const char* body, size_t len)
{
    char header[512];
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %zu\r\n"
        "Connection: close\r\n"
        "\r\n",
        code, status_text(code), mime, len);
    if (write_all(fd, header, n) < 0)
        return;
    write_all(fd, body, len);
}

void send_error(int fd, int code)
{
    char body[128];
    int n = snprintf(body, sizeof(body),
        "<html><body><h1>%d %s</h1></body></html>",
        code, status_text(code));
    send_response(fd, code, "text/html", body, n);
}
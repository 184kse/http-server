#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "utils.h"

const char* get_mime_type(const char* path)
{
    const char* dot = strrchr(path, '.');
    if (dot == NULL)
        return "application/octet-stream";
    if (strcmp(dot, ".html") == 0) return "text/html";
    if (strcmp(dot, ".css") == 0)  return "text/css";
    if (strcmp(dot, ".js") == 0)   return "application/javascript";
    if (strcmp(dot, ".png") == 0)  return "image/png";
    if (strcmp(dot, ".jpg") == 0)  return "image/jpeg";
    if (strcmp(dot, ".txt") == 0)  return "text/plain";
    return "application/octet-stream";
}

char* read_file(const char* path, size_t* len)
{
    struct stat st;
    if (stat(path, &st) < 0 || !S_ISREG(st.st_mode))
        return NULL;

    FILE* f = fopen(path, "rb");
    if (f == NULL)
        return NULL;

    char* buf = malloc(st.st_size + 1);
    if (buf == NULL) {
        fclose(f);
        return NULL;
    }

    size_t n = fread(buf, 1, st.st_size, f);
    buf[n] = '\0';
    fclose(f);
    *len = n;
    return buf;
}
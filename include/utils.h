#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

const char* get_mime_type(const char* path);
char* read_file(const char* path, size_t* len);

#endif
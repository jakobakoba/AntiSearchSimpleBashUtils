#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>

void* xmalloc(size_t size);
void print_error(const char* prefix, const char* message);
FILE* xfopen(const char* path, const char* mode);

#endif
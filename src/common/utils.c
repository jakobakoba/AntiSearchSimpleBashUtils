#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

void* xmalloc(size_t size) {
  void* ptr = NULL;
  int error = 0;

  ptr = malloc(size);
  if (!ptr) {
    perror("malloc failed");
    error = 1;
  }

  return error ? NULL : ptr;
}

void print_error(const char* prefix, const char* message) {
  fprintf(stderr, "%s: %s\n", prefix, message);
}

FILE* xfopen(const char* path, const char* mode) {
  FILE* fp = NULL;
  int error = 0;

  fp = fopen(path, mode);
  if (!fp) {
    print_error("Error opening file", path);
    error = 1;
  }

  return error ? NULL : fp;
}
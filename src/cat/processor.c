#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/utils.h"
#include "cat.h"

#define BUFFER_SIZE 4096

void process_cat_file(FILE* file, const CatOptions* opts) {
  char buffer[BUFFER_SIZE];
  int line_num = 1;
  int prev_empty = 0;

  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    size_t len = strlen(buffer);
    int is_blank = (len == 1 && buffer[0] == '\n') || (len == 0);

    if (opts->squeeze_blank && is_blank) {
      if (prev_empty) {
        continue;
      }
      prev_empty = 1;
    } else {
      prev_empty = 0;
    }

    if (opts->number_nonblank && !is_blank) {
      printf("%6d\t", line_num++);
    } else if (opts->number) {
      printf("%6d\t", line_num++);
    }

    for (size_t i = 0; i < len; i++) {
      unsigned char c = buffer[i];

      if (opts->show_ends && c == '\n') {
        putchar('$');
      }

      if (opts->show_tabs && c == '\t') {
        printf("^I");
        continue;
      }

      if (opts->show_nonprinting && c != '\n' && c != '\t') {
        if (c < 32 || c == 127) {
          printf(c == 127 ? "^?" : "^%c", c + 64);
          continue;
        }
      }

      putchar(c);
    }
  }
}
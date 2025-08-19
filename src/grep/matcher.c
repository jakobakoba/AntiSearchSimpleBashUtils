#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/utils.h"
#include "grep.h"

void process_grep_file(FILE* file, const GrepOptions* opts,
                       const char* filename, int file_count) {
  regex_t regex;
  int flags = REG_EXTENDED | (opts->ignore_case ? REG_ICASE : 0);
  char buffer[4096];
  int line_num = 0, match_count = 0;
  int print_filename = (file_count > 1 && !opts->files_with_matches);

  if (regcomp(&regex, opts->pattern, flags) != 0) {
    print_error("s21_grep", "Invalid regex pattern");
    return;
  }

  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    line_num++;
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
      buffer[len - 1] = '\0';
    }

    int match = (regexec(&regex, buffer, 0, NULL, 0) == 0);
    if (opts->invert_match) match = !match;

    if (match) {
      match_count++;
      if (opts->files_with_matches) {
        printf("%s\n", filename);
        break;
      }
      if (opts->count) continue;

      if (print_filename) printf("%s:", filename);
      if (opts->line_number) printf("%d:", line_num);
      printf("%s\n", buffer);
    }
  }

  if (opts->count) {
    if (print_filename) printf("%s:", filename);
    printf("%d\n", match_count);
  }

  regfree(&regex);
}
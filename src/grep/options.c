#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../common/utils.h"
#include "grep.h"

int parse_grep_options(int argc, char* argv[], GrepOptions* opts, char*** files,
                       int* file_count) {
  int status = 0;
  memset(opts, 0, sizeof(GrepOptions));
  opts->pattern = xmalloc(1024);
  opts->pattern[0] = '\0';

  int opt;
  while ((opt = getopt(argc, argv, "e:ivcln")) != -1) {
    switch (opt) {
      case 'e':
        if (opts->pattern[0] != '\0') strcat(opts->pattern, "|");
        strcat(opts->pattern, optarg);
        break;
      case 'i':
        opts->ignore_case = 1;
        break;
      case 'v':
        opts->invert_match = 1;
        break;
      case 'c':
        opts->count = 1;
        break;
      case 'l':
        opts->files_with_matches = 1;
        break;
      case 'n':
        opts->line_number = 1;
        break;
      default:
        status = -1;
    }
    if (status != 0) break;
  }

  // Проверка наличия шаблона
  if (status == 0) {
    if (opts->pattern[0] == '\0') {
      if (optind < argc) {
        strcpy(opts->pattern, argv[optind]);
        optind++;
      } else {
        print_error("s21_grep", "Pattern not specified");
        status = -1;
      }
    }
  }

  // Обработка файлов
  if (status == 0) {
    *file_count = argc - optind;
    if (*file_count == 0) {
      print_error("s21_grep", "No files specified");
      status = -1;
    } else {
      *files = xmalloc(*file_count * sizeof(char*));
      for (int i = 0; i < *file_count; i++) {
        (*files)[i] = argv[optind + i];
      }
    }
  }

  if (status != 0) {
    free(opts->pattern);
    if (files && *files) free(*files);
  }

  return status;
}
#include "cat.h"

#include <stdio.h>
#include <stdlib.h>

#include "../common/utils.h"

int main(int argc, char* argv[]) {
  int exit_code = EXIT_SUCCESS;
  CatOptions opts;
  char** files = NULL;
  int file_count = 0;

  if (parse_cat_options(argc, argv, &opts, &files, &file_count)) {
    print_error("s21_cat", "Invalid arguments");
    exit_code = EXIT_FAILURE;
  } else {
    for (int i = 0; i < file_count; i++) {
      FILE* fp = xfopen(files[i], "r");
      if (!fp) {
        exit_code = EXIT_FAILURE;
        continue;
      }
      process_cat_file(fp, &opts);
      fclose(fp);
    }
  }

  if (files) {
    free(files);
  }
  return exit_code;
}
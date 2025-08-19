#include "grep.h"

#include "../common/utils.h"

int main(int argc, char *argv[]) {
  GrepOptions opts = {0};
  char **files = NULL;
  int file_count = 0;
  int exit_code = EXIT_SUCCESS;

  if (parse_grep_options(argc, argv, &opts, &files, &file_count) != 0) {
    print_error("s21_grep", "Invalid arguments");
    exit_code = EXIT_FAILURE;
  }

  if (exit_code == EXIT_SUCCESS) {
    for (int i = 0; i < file_count; i++) {
      FILE *fp = xfopen(files[i], "r");
      if (fp) {
        process_grep_file(fp, &opts, files[i], file_count);
        fclose(fp);
      } else {
        exit_code = EXIT_FAILURE;
      }
    }
  }

  if (files) free(files);
  if (opts.pattern) free(opts.pattern);

  return exit_code;
}
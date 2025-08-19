#include <getopt.h>
#include <string.h>

#include "../common/utils.h"
#include "cat.h"
/**
 * @param argc Количество аргументов командной строки (из main)
 * @param argv Содержит аргументы командной строки в виде строк.
 * @param opts Указатель на структуру для хранения флагов
 * @param files Указатель на массив для хранения имён файлов
 * @param file_count Указатель на переменную для числа файлов
 */

int parse_cat_options(int argc, char* argv[], CatOptions* opts, char*** files,
                      int* file_count) {
  static struct option long_opts[] = {
      {"number-nonblank", no_argument, NULL, 'b'},
      {"number", no_argument, NULL, 'n'},
      {"squeeze-blank", no_argument, NULL, 's'},
      {0, 0, 0, 0}};

  memset(opts, 0, sizeof(CatOptions));
  int opt;
  while ((opt = getopt_long(argc, argv, "+beEnstTv", long_opts, NULL)) != -1) {
    switch (opt) {
      case 'b':
        opts->number_nonblank = 1;
        opts->number = 0;
        break;
      case 'e':
        opts->show_ends = 1;
        opts->show_nonprinting = 1;
        break;
      case 'E':
        opts->show_ends = 1;
        break;
      case 'n':
        if (!opts->number_nonblank) opts->number = 1;
        break;
      case 's':
        opts->squeeze_blank = 1;
        break;
      case 't':
        opts->show_tabs = 1;
        opts->show_nonprinting = 1;
        break;
      case 'T':
        opts->show_tabs = 1;
        break;
      case 'v':
        opts->show_nonprinting = 1;
        break;
      default:
        return -1;
    }
  }

  *file_count = argc - optind;
  *files = xmalloc(*file_count * sizeof(char*));
  for (int i = 0; i < *file_count; i++) {
    (*files)[i] = argv[optind + i];
  }
  return 0;
}
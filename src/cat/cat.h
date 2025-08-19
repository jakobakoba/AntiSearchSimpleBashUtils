#ifndef CAT_H
#define CAT_H

#include <stdio.h>

typedef struct {
  int number_nonblank;  // -b и --number-nonblank: нумерует только непустые
                        // строки
  int show_ends;  // -e: показывает $ в конце строк (с активацией -v) -E (GNU):
                  // показывает $ БЕЗ активации -v
  int number;     // -n и --number: нумерует все строки
  int squeeze_blank;  // -s и --squeeze-blank: сжимает пустые строки
  int show_tabs;      // -t: показывает ^I для табов (с активацией -v) -T (GNU):
                      // показывает ^I БЕЗ активации -v
  int show_nonprinting;  // -v: показывает непечатаемые символы
} CatOptions;

void process_cat_file(FILE* file, const CatOptions* opts);
int parse_cat_options(int argc, char* argv[], CatOptions* opts, char*** files,
                      int* file_count);

#endif
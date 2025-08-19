#ifndef GREP_H
#define GREP_H

#include <regex.h>
#include <stdio.h>

typedef struct {
  int ignore_case;         // -i Игнорирует различия регистра.
  int invert_match;        // -v Инвертирует смысл поиска соответствий
  int count;               // -c Выводит только количество совпадающих строк
  int files_with_matches;  // -l Выводит только совпадающие файлы
  int line_number;  // -n Предваряет каждую строку вывода номером строки из
                    // файла ввода
  char* pattern;    // -e Шаблон
} GrepOptions;

void process_grep_file(FILE* file, const GrepOptions* opts,
                       const char* filename, int file_count);
int parse_grep_options(int argc, char* argv[], GrepOptions* opts, char*** files,
                       int* file_count);

#endif
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -D_POSIX_C_SOURCE=201712L
COMMON_SRC = ../common/utils.c
COMMON_OBJ = $(COMMON_SRC:.c=.o)

SRC = grep.c options.c matcher.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean test

all: s21_grep

s21_grep: $(OBJ) $(COMMON_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(COMMON_OBJ): $(COMMON_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_grep 
	./test_grep.sh

clean:
	rm -f *.o s21_grep $(COMMON_OBJ)
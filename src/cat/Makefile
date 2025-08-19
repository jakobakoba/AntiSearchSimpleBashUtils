CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror
COMMON_SRC = ../common/utils.c
COMMON_OBJ = $(COMMON_SRC:.c=.o)

SRC = cat.c options.c processor.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean test

all: s21_cat

s21_cat: $(OBJ) $(COMMON_OBJ)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(COMMON_OBJ): $(COMMON_SRC)
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_cat
	bash test_cat.sh

clean:
	rm -f *.o s21_cat $(COMMON_OBJ)
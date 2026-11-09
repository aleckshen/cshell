CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -g -std=c11 -D_POSIX_C_SOURCE=200809L
SRC     = $(wildcard src/*.c)
OBJ     = $(SRC:.c=.o)

cshell: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f cshell src/*.o

.PHONY: clean

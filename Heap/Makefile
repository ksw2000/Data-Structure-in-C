cc = gcc
src = $(wildcard *.c)
bin = $(patsubst %.c,bin/%,$(src))

all: $(bin)

bin/%: %.c
	@mkdir -p bin
	$(cc) -std=c99 -fsanitize=address -Wall -Wextra -g -o "$@" "$<"

clean:
	rm -rf bin

.PHONY: all clean


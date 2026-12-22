cc = gcc
src = $(wildcard *.c)
bin = $(patsubst %.c,bin/%,$(src))
inc = $(wildcard include/*.c)
obj = $(patsubst include/%.c,bin/obj/%.o,$(inc))

all: $(obj) $(bin)

bin/obj/%.o: include/%.c
	@mkdir -p bin/obj
	$(cc) -std=c99 -fsanitize=address -Wall -Wextra -g -c -o "$@" -I./include $<

bin/%: %.c $(obj)
	@mkdir -p bin
	$(cc) -std=c99 -fsanitize=address -Wall -Wextra -g -o "$@" -I./include $^

clean:
	rm -rf bin

.PHONY: all clean
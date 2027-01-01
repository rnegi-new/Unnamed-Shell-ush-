CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra

.PHONY: all clean

all: ush_compile

ush_compile: Unnamed\ Unix\ Shell/main.c
	$(CC) $(CFLAGS) 'Unnamed Unix Shell/main.c' -o ush
	./ush

clean:
	rm -f ush

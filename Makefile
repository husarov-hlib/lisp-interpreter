WARNINGS := -Wall -Wextra -Wpedantic -Wshadow -Wwrite-strings -Wstrict-prototypes -Wmissing-prototypes -Wformat=2 -Wundef -Wimplicit-fallthrough
CFLAGS := -std=c23 -g -fsanitize=address,undefined $(WARNINGS)
SOURCES := $(wildcard *.c *.h)

main: $(SOURCES)
	$(CC) $(CFLAGS) $(wildcard *.c) -o main

test: main
	./test.sh

clean:
	rm -f main

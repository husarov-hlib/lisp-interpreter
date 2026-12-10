WARNINGS := -Wall -Wextra -Wpedantic -Wshadow -Wwrite-strings -Wstrict-prototypes -Wmissing-prototypes -Wformat=2 -Wundef -Wimplicit-fallthrough
CFLAGS := -std=c23 $(WARNINGS) -g -fsanitize=address,undefined -MMD -MP
OBJECTS := $(patsubst %.c,%.o,$(wildcard *.c))

main: $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o main

run: main
	ASAN_OPTIONS=detect_leaks=0 ./main $(FILE)

debug: main
	ASAN_OPTIONS=detect_leaks=0:abort_on_error=1 gdb -x gdbinit --args ./main $(FILE)

test: main
	./test.sh

clean:
	rm -f *.o *.d main

-include $(OBJECTS:.o=.d)

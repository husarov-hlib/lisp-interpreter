#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include <string.h>

#include "error.h"
#include "span.h"


const char *source;


static int count_lines(const char *cursor) {
    int lines = 1;

    for (const char *c = source; c < cursor; c++)
        if (*c == '\n')
            lines++;

    return lines;
}

static const char *find_line_start(const char *cursor) {
    while (cursor > source && cursor[-1] != '\n')
        cursor--;

    return cursor;
}

static void print_repeated(char c, int count) {
    for (int i = 0; i < count; i++)
        putc(c, stderr);
}

noreturn void error_at(Span span, const char *format, ...) {
    va_list arguments;

    fflush(stdout);

    va_start(arguments, format);
    fprintf(stderr, "error: ");
    vfprintf(stderr, format, arguments);
    putc('\n', stderr);
    va_end(arguments);

    int line_number = count_lines(span.start);
    const char *line_start = find_line_start(span.start);
    int line_length = strcspn(line_start, "\n");

    fprintf(stderr, "%3d | %.*s\n", line_number, line_length, line_start);

    fprintf(stderr, "    | ");
    print_repeated(' ', span.start - line_start);
    print_repeated('^', span.length);
    putc('\n', stderr);

    exit(1);
}

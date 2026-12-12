#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdnoreturn.h>
#include <string.h>

#include "error.h"
#include "span.h"


static int count_lines(Span span) {
    int lines = 1;

    for (const char *c = span.source->text; c < span.start; c++)
        if (*c == '\n')
            lines++;

    return lines;
}

static const char *find_line_start(Span span) {
    const char *cursor = span.start;

    while (cursor > span.source->text && cursor[-1] != '\n')
        cursor--;

    return cursor;
}

static void print_repeated(char c, int count) {
    for (int i = 0; i < count; i++)
        putc(c, stderr);
}

noreturn void error_at(Span span, const char *format, ...) {
    assert(span.source != NULL);

    va_list arguments;

    fflush(stdout);

    va_start(arguments, format);
    fprintf(stderr, "error: ");
    vfprintf(stderr, format, arguments);
    putc('\n', stderr);
    va_end(arguments);

    int line_number = count_lines(span);
    const char *line_start = find_line_start(span);
    int line_length = strcspn(line_start, "\n");

    fprintf(stderr, "%3d | %.*s\n", line_number, line_length, line_start);

    fprintf(stderr, "    | ");
    print_repeated(' ', span.start - line_start);
    print_repeated('^', span.length);
    putc('\n', stderr);

    exit(1);
}

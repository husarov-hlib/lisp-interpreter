#include <stdio.h>
#include <stdlib.h>

#include "eval.h"
#include "parser.h"


const char *__asan_default_options();

const char *__asan_default_options() {
    return "detect_leaks=0";
}


static char *read_file(const char *path) {
    FILE *file = fopen(path, "rb");

    if (file == NULL) {
        perror(path);
        exit(1);
    }

    char *text = NULL;
    size_t length = 0;
    size_t capacity = 2048;

    do {
        capacity *= 2;
        text = realloc(text, capacity);
        length += fread(text + length, 1, capacity - length, file);
    } while (length == capacity);

    text[length] = '\0';

    if (ferror(file)) {
        perror(path);
        exit(1);
    }

    fclose(file);

    return text;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: %s <file>\n", argv[0]);
        return 1;
    }

    Source source = {
        .name = argv[1],
        .text = read_file(argv[1])
    };

    eval_program(parse_program(&source));

    return 0;
}

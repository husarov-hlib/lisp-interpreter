#ifndef SPAN_H
#define SPAN_H

#include <assert.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    const char *name;
    const char *text;
} Source;

typedef struct {
    const Source *source;
    const char *start;
    int length;
} Span;

static const Span NO_SPAN = {
    .source = NULL,
    .start = NULL,
    .length = 0
};

static inline Span empty_span_at(const Source *source, const char *position) {
    return (Span) {
        .source = source,
        .start = position,
        .length = 0
    };
}

static inline const char *span_end(Span span) {
    return span.start + span.length;
}

static inline Span span_between(const Source *source, const char *start, const char *end) {
    return (Span) {
        .source = source,
        .start = start,
        .length = (int) (end - start)
    };
}

static inline Span span_cover(Span first, Span last) {
    assert(first.source == last.source);

    return span_between(first.source, first.start, span_end(last));
}

static inline Span string_to_span(const char *string) {
    return (Span) {
        .source = NULL,
        .start = string,
        .length = (int) strlen(string)
    };
}

static inline char *span_to_string(Span span) {
    return strndup(span.start, span.length);
}

static inline bool span_equals(Span a, Span b) {
    return a.length == b.length
        && strncmp(a.start, b.start, a.length) == 0;
}

static inline bool span_equals_string(Span span, const char *string) {
    return span_equals(span, string_to_span(string));
}

#endif

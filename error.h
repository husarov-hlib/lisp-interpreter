#ifndef ERROR_H
#define ERROR_H

#include <stdnoreturn.h>

#include "span.h"

extern const char *source;

noreturn void error_at(Span span, const char *format, ...)
    __attribute__((format(printf, 2, 3)));

#endif

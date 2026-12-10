#include <stdlib.h>

#include "intern.h"
#include "span.h"


typedef struct InternedSymbol {
    const char *symbol;
    struct InternedSymbol *next;
} InternedSymbol;


static InternedSymbol *interned_symbols;


const char *intern_span(Span span) {
    for (InternedSymbol *entry = interned_symbols; entry != NULL; entry = entry->next)
        if (span_equals_string(span, entry->symbol))
            return entry->symbol;

    InternedSymbol *new_entry = malloc(sizeof(InternedSymbol));
    new_entry->symbol = span_to_string(span);
    new_entry->next = interned_symbols;
    interned_symbols = new_entry;

    return new_entry->symbol;
}

const char *intern_string(const char *string) {
    return intern_span(string_to_span(string));
}

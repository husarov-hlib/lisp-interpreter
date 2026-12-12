#include <assert.h>
#include <string.h>

#include "error.h"
#include "tokenizer.h"


static const char DELIMITERS[] = " \t\r\n();\"";


static Token scan_word(const Source *source, const char *cursor) {
    Span word = {
        .source = source,
        .start = cursor,
        .length = strcspn(cursor, DELIMITERS)
    };

    assert(word.length > 0);

    return (Token) {TOKEN_ATOM, word};
}

static Token scan_string(const Source *source, const char *cursor) {
    const char *closing_quote = strchr(cursor + 1, '"');

    if (closing_quote == NULL)
        error_at((Span) {source, cursor, 1}, "unterminated string literal");

    return (Token) {TOKEN_ATOM, span_between(source, cursor, closing_quote + 1)};
}

Token scan_token(const Source *source, const char *cursor) {
    switch (*cursor) {
        case ' ':
        case '\t':
        case '\r':
        case '\n': return scan_token(source, cursor + 1);
        case ';':  return scan_token(source, cursor + strcspn(cursor, "\n"));
        case '\0': return (Token) {TOKEN_EOF,         (Span) {source, cursor, 0}};
        case '(':  return (Token) {TOKEN_LEFT_PAREN,  (Span) {source, cursor, 1}};
        case ')':  return (Token) {TOKEN_RIGHT_PAREN, (Span) {source, cursor, 1}};
        case '"':  return scan_string(source, cursor);
        default:   return scan_word(source, cursor);
    }
}

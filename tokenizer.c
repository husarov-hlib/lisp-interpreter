#include <assert.h>
#include <string.h>

#include "tokenizer.h"


static const char DELIMITERS[] = " \t\r\n();";


static Token scan_atom(const Source *source, const char *cursor) {
    Span atom = {
        .source = source,
        .start = cursor,
        .length = strcspn(cursor, DELIMITERS)
    };

    assert(atom.length > 0);

    return (Token) {TOKEN_ATOM, atom};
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
        default:   return scan_atom(source, cursor);
    }
}

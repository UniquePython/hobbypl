#include <string.h>

#include "checkedmath.h"
#include "lexer.h"

// === HELPERS ===

static inline bool is_at_end(const Lexer *lexer)
{
    return lexer->cursor >= lexer->length;
}

static char peek_by(const Lexer *lexer, size_t offset)
{
    if (is_at_end(lexer))
        return '\0';

    size_t index;
    if (!checked_add_size(lexer->cursor, offset, &index) || index >= lexer->length)
        return '\0';

    return lexer->source[index];
}

static inline char peek(const Lexer *lexer)
{
    return peek_by(lexer, 0);
}

static inline char next(const Lexer *lexer)
{
    return peek_by(lexer, 1);
}

static char advance(Lexer *lexer)
{
    char current = peek(lexer);

    if (!is_at_end(lexer))
        lexer->cursor++;

    return current;
}

// === PUBLIC API ===

bool lexer_new(const char *source, Lexer *out)
{
    if (source == NULL || out == NULL)
        return false;

    *out = (Lexer){
        .source = source,
        .length = strlen(source),
        .cursor = 0,
    };

    return true;
}

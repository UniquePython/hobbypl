#include <string.h>

#include "checkedmath.h"
#include "lexer.h"
#include "token.h"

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

static inline bool is_whitespace(char chr)
{
    switch (chr)
    {
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case ' ':
        return true;

    default:
        return false;
    }
}

static void skip_whitespace(Lexer *lexer)
{
    while (is_whitespace(peek(lexer)))
        advance(lexer);
}

static void skip_comment(Lexer *lexer)
{
    if (peek(lexer) == '#')
        while (!is_at_end(lexer) && peek(lexer) != '\n')
            advance(lexer);
}

static void skip_trivia(Lexer *lexer)
{
    for (;;)
    {
        skip_whitespace(lexer);
        skip_comment(lexer);

        if (is_at_end(lexer) || (!is_whitespace(peek(lexer)) && peek(lexer) != '#'))
            break;
    }
}

// === PUBLIC API ===

// ====== LexerOutput ======

LexerOutput lexer_ok(DynArr tokens)
{
    return (LexerOutput){
        .isok = true,
        .as.tokens = tokens,
    };
}

LexerOutput lexer_err(Diagnostic diagnostic)
{
    return (LexerOutput){
        .isok = false,
        .as.error = diagnostic,
    };
}

// ====== Lexer ======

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

bool lex(Lexer *lexer, LexerOutput *out)
{
    DynArr tokens;
    if (!dynarr_new(ITEM_BY_VALUE(Token), 0, &tokens))
        return false;

    skip_trivia(lexer);
    if (!is_at_end(lexer))
    {
        dynarr_destroy(&tokens);
        *out = lexer_err((Diagnostic){
            .code = DC_001,
            .as.dc001.chr = peek(lexer),
        });
        return true;
    }
    else
    {
        Token token = token_eof(lexer->cursor);
        if (!dynarr_push(&tokens, &token))
            return false;

        *out = lexer_ok(tokens);
        return true;
    }
}

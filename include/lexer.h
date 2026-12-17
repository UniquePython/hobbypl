#ifndef LEXER_H_
#define LEXER_H_

#include <stdbool.h>
#include <stddef.h>

#include "diagnostic.h"
#include "dynarr.h"

typedef struct LexerOutput
{
    bool isok;

    union
    {
        Diagnostic error;
        DynArr tokens;

    } as;

} LexerOutput;

LexerOutput lexer_ok(DynArr tokens);
LexerOutput lexer_err(Diagnostic diagnostic);

typedef struct Lexer
{
    const char *source;
    size_t length;

    size_t cursor;

} Lexer;

bool lexer_new(const char *source, Lexer *out);

bool lex(Lexer *lexer, LexerOutput *out);

#endif

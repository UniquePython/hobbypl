#ifndef LEXER_H_
#define LEXER_H_

#include <stdbool.h>
#include <stddef.h>

#include "diagnostic.h"
#include "dynarr.h"
#include "source.h"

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
    Source source;
    size_t cursor;

} Lexer;

Lexer lexer_new(Source source);

bool lex(Lexer *lexer, LexerOutput *out);

#endif

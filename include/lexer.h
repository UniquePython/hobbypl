#ifndef LEXER_H_
#define LEXER_H_

#include <stdbool.h>
#include <stddef.h>

#include "diagnostic.h"
#include "dynarr.h"

typedef struct Lexer
{
    const char *source;
    size_t length;

    size_t cursor;

} Lexer;

typedef struct LexerOutput
{
    bool isok;

    union
    {
        Diagnostic error;
        DynArr tokens;

    } as;

} LexerOutput;

bool lexer_new(const char *source, Lexer *out);

bool lex(Lexer *lexer, LexerOutput *out);

#endif

#ifndef LEXER_H_
#define LEXER_H_

#include <stdbool.h>
#include <stddef.h>

typedef struct Lexer
{
    const char *source;
    size_t cursor;

} Lexer;

bool lexer_new(const char *source, Lexer *out);

#endif

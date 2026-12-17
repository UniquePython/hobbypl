#ifndef TOKEN_H_
#define TOKEN_H_

#include "span.h"
#include "tokenkind.c"

typedef struct Token
{
    Span span;
    TokenKind kind;

} Token;

#endif

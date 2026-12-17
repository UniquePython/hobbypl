#ifndef TOKEN_H_
#define TOKEN_H_

#include "span.h"
#include "tokenkind.h"

typedef struct Token
{
    Span span;
    TokenKind kind;

} Token;

Token token_new(TokenKind kind, Span span);
Token token_eof(size_t at);

#endif

#include "token.h"

Token token_new(TokenKind kind, Span span)
{
    return (Token){
        .kind = kind,
        .span = span,
    };
}

Token token_eof(size_t at)
{
    return token_new(TK_EOF, span_zero(at));
}

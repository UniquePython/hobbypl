#include "string.h"

#include "lexer.h"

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

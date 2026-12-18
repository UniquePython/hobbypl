#include <stdio.h>
#include <string.h>

#include "diagnostic.h"
#include "dmsg.h"
#include "lexer.h"

int main(void)
{
    const char *code = "123 let const mut fn if else when while break continue return i32 bool true false unit uninit ident789 ( ) { } ; , : + - * / % == != < <= > >= && || ! # This is a comment";
    Source source = {
        .text = code,
        .length = strlen(code),
    };

    Lexer lexer = lexer_new(source);

    LexerOutput output;
    if (!lex(&lexer, &output))
    {
        printf("[ERROR] failed to lex source code\n");
        return 1;
    }

    if (!output.isok)
    {
        switch (output.as.error.code)
        {
        case DC_001:
        case DC_002:
        {
            Span span = output.as.error.span;
            printf("[ERROR] ");
            printf(dmsg[output.as.error.code], (int)(span.end - span.start), lexer.source.text + span.start);
            putchar('\n');
            break;
        }

        case DC_COUNT:
        default:
            printf("[ERROR] unkown error while lexing\n");
        }
    }
    else
    {
        printf("[SUCCESS] lexing succeeded and produced %zu tokens\n", output.as.tokens.length);
    }

    return 0;
}

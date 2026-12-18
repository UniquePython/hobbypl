#ifndef TOKENKIND_H_
#define TOKENKIND_H_

typedef enum TokenKind
{
    // Keywords

    TK_LET,
    TK_CONST,
    TK_MUT,
    TK_FN,
    TK_IF,
    TK_ELSE,
    TK_WHEN,
    TK_WHILE,
    TK_BREAK,
    TK_CONTINUE,
    TK_RETURN,
    TK_I32,
    TK_BOOL,
    TK_TRUE,
    TK_FALSE,
    TK_UNIT,
    TK_UNINIT,

    // Literals

    TK_INT_LIT,

    // Punctuation

    TK_PLUS,
    TK_MINUS,
    TK_STAR,
    TK_FSLASH,
    TK_PERCENT,
    TK_EQEQ,
    TK_BANGEQ,
    TK_LT,
    TK_GT,
    TK_LTEQ,
    TK_GTEQ,
    TK_ANDAND,
    TK_PIPEPIPE,
    TK_BANG,
    TK_EQ,
    TK_LPAREN,
    TK_RPAREN,
    TK_LBRACE,
    TK_RBRACE,
    TK_SEMICOLON,
    TK_COLON,
    TK_COMMA,

    // --- Identifier

    TK_IDENTIFIER,

    // --- Special

    TK_EOF,
    TK_NONE,

} TokenKind;

#endif

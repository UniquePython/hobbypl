#ifndef TOKENKIND_H_
#define TOKENKIND_H_

typedef enum TokenKind
{
    // Keywords

    LET,
    CONST,
    MUT,
    FN,
    IF,
    ELSE,
    WHEN,
    WHILE,
    BREAK,
    CONTINUE,
    RETURN,
    I32,
    BOOL,
    TRUE,
    FALSE,
    UNIT,
    UNINIT,

    // Punctuation

    PLUS,
    MINUS,
    STAR,
    FSLASH,
    PERCENT,
    EQEQ,
    BANGEQ,
    LT,
    GT,
    LTEQ,
    GTEQ,
    ANDAND,
    PIPEPIPE,
    BANG,
    EQ,
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    SEMICOLON,
    COLON,
    COMMA,

    // --- Identifier

    IDENTIFIER,

    // --- Special

    EOF,

} TokenKind;

#endif

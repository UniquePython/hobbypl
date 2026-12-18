#include <string.h>

#include "checkedmath.h"
#include "lexer.h"
#include "token.h"

// === DATA ===

typedef struct TokenRule
{
    const char *text;
    TokenKind kind;

} TokenRule;

static const TokenRule PUNCT_TABLE[] = {
    {"(", TK_LPAREN},
    {")", TK_RPAREN},
    {"{", TK_LBRACE},
    {"}", TK_RBRACE},
    {";", TK_SEMICOLON},
    {",", TK_COMMA},
    {":", TK_COLON},
    {"+", TK_PLUS},
    {"-", TK_MINUS},
    {"*", TK_STAR},
    {"/", TK_FSLASH},
    {"%", TK_PERCENT},
    {"==", TK_EQEQ},
    {"!=", TK_BANGEQ},
    {"<=", TK_LTEQ},
    {">=", TK_GTEQ},
    {"<", TK_LT},
    {">", TK_GT},
    {"&&", TK_ANDAND},
    {"||", TK_PIPEPIPE},
    {"!", TK_BANG},
    {"=", TK_EQ},
    {NULL, TK_NONE},
};

static const TokenRule KEYWORD_TABLE[] = {
    {"let", TK_LET},
    {"const", TK_CONST},
    {"mut", TK_MUT},
    {"fn", TK_FN},
    {"if", TK_IF},
    {"else", TK_ELSE},
    {"when", TK_WHEN},
    {"while", TK_WHILE},
    {"break", TK_BREAK},
    {"continue", TK_CONTINUE},
    {"return", TK_RETURN},
    {"i32", TK_I32},
    {"bool", TK_BOOL},
    {"true", TK_TRUE},
    {"false", TK_FALSE},
    {"unit", TK_UNIT},
    {"uninit", TK_UNINIT},
    {NULL, TK_NONE},
};

// === HELPERS ===

static inline bool is_at_end(const Lexer *lexer)
{
    return lexer->cursor >= lexer->length;
}

static char peek_by(const Lexer *lexer, size_t offset)
{
    if (is_at_end(lexer))
        return '\0';

    size_t index;
    if (!checked_add_size(lexer->cursor, offset, &index) || index >= lexer->length)
        return '\0';

    return lexer->source[index];
}

static inline char peek(const Lexer *lexer)
{
    return peek_by(lexer, 0);
}

static inline char next(const Lexer *lexer)
{
    return peek_by(lexer, 1);
}

static char advance(Lexer *lexer)
{
    char current = peek(lexer);

    if (!is_at_end(lexer))
        lexer->cursor++;

    return current;
}

static inline bool is_whitespace(char chr)
{
    switch (chr)
    {
    case '\t':
    case '\n':
    case '\v':
    case '\f':
    case '\r':
    case ' ':
        return true;

    default:
        return false;
    }
}

static void skip_whitespace(Lexer *lexer)
{
    while (is_whitespace(peek(lexer)))
        advance(lexer);
}

static void skip_comment(Lexer *lexer)
{
    if (peek(lexer) == '#')
        while (!is_at_end(lexer) && peek(lexer) != '\n')
            advance(lexer);
}

static void skip_trivia(Lexer *lexer)
{
    for (;;)
    {
        skip_whitespace(lexer);
        skip_comment(lexer);

        if (is_at_end(lexer) || (!is_whitespace(peek(lexer)) && peek(lexer) != '#'))
            break;
    }
}

static bool lex_eof(const Lexer *lexer, DynArr *tokens, bool *out_eof)
{
    *out_eof = false;

    if (!is_at_end(lexer))
        return true;

    Token token = token_eof(lexer->cursor);

    if (!dynarr_push(tokens, &token))
        return false;

    *out_eof = true;
    return true;
}

static bool match_punct(const Lexer *lexer, TokenKind *out_kind, size_t *out_len)
{
    const TokenRule *best = NULL;
    size_t best_len = 0;

    for (const TokenRule *rule = PUNCT_TABLE; rule->text != NULL && rule->kind != TK_NONE; rule++)
    {
        size_t rule_len = strlen(rule->text);

        size_t end;
        if (!checked_add_size(lexer->cursor, rule_len, &end) || end > lexer->length)
            continue;

        if (strncmp(&lexer->source[lexer->cursor], rule->text, rule_len) != 0)
            continue;

        if (best == NULL || rule_len > best_len)
        {
            best = rule;
            best_len = rule_len;
        }
    }

    if (best == NULL)
        return false;

    *out_kind = best->kind;
    *out_len = best_len;

    return true;
}

static bool lex_punct(Lexer *lexer, size_t start, DynArr *tokens, bool *out_matched)
{
    *out_matched = false;

    TokenKind kind;
    size_t len;

    if (!match_punct(lexer, &kind, &len))
        return true;

    lexer->cursor += len;

    Token token = token_new(kind, span_new(start, lexer->cursor));

    if (!dynarr_push(tokens, &token))
        return false;

    *out_matched = true;
    return true;
}

static inline bool is_al(char chr)
{
    return ('A' <= chr && chr <= 'Z') || ('a' <= chr && chr <= 'z');
}

static inline bool is_num(char chr)
{
    return '0' <= chr && chr <= '9';
}

static inline bool is_alnum(char chr)
{
    return is_al(chr) || is_num(chr);
}

static void lookup_keyword(const char *text, size_t len, TokenKind *out_kind)
{
    for (const TokenRule *rule = KEYWORD_TABLE; rule->text != NULL && rule->kind != TK_NONE; rule++)
        if (strlen(rule->text) == len && strncmp(rule->text, text, len) == 0)
            *out_kind = rule->kind;
}

static bool lex_word(Lexer *lexer, size_t start, DynArr *tokens, bool *out_matched)
{
    *out_matched = false;

    if (!is_al(peek(lexer)))
        return true;

    while (is_alnum(peek(lexer)))
        advance(lexer);

    TokenKind kind = TK_IDENTIFIER;
    lookup_keyword(lexer->source + start, lexer->cursor - start, &kind);

    Token token = token_new(kind, span_new(start, lexer->cursor));

    if (!dynarr_push(tokens, &token))
        return false;

    *out_matched = true;
    return true;
}

static bool lex_num(Lexer *lexer, size_t start, DynArr *tokens, bool *out_matched)
{
    *out_matched = false;

    if (!is_num(peek(lexer)))
        return true;

    while (is_num(peek(lexer)))
        advance(lexer);

    Token token = token_new(TK_INT_LIT, span_new(start, lexer->cursor));

    if (!dynarr_push(tokens, &token))
        return false;

    *out_matched = true;
    return true;
}

// === PUBLIC API ===

// ====== LexerOutput ======

LexerOutput lexer_ok(DynArr tokens)
{
    return (LexerOutput){
        .isok = true,
        .as.tokens = tokens,
    };
}

LexerOutput lexer_err(Diagnostic diagnostic)
{
    return (LexerOutput){
        .isok = false,
        .as.error = diagnostic,
    };
}

// ====== Lexer ======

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

bool lex(Lexer *lexer, LexerOutput *out)
{
    if (lexer == NULL || out == NULL)
        return false;

    DynArr tokens;

    if (!dynarr_new(ITEM_BY_VALUE(Token), 0, &tokens))
        return false;

    for (;;)
    {
        skip_trivia(lexer);

        // === EOF ===

        bool eof;
        if (!lex_eof(lexer, &tokens, &eof))
            goto cleanup;

        if (eof)
            break;

        size_t start = lexer->cursor;

        // === PUNCT ===

        bool matched;
        if (!lex_punct(lexer, start, &tokens, &matched))
            goto cleanup;

        if (matched)
            continue;

        // === WORD ===

        matched = false;
        if (!lex_word(lexer, start, &tokens, &matched))
            goto cleanup;

        if (matched)
            continue;

        // === NUMBER ===

        bool num_matched;
        if (!lex_num(lexer, start, &tokens, &num_matched))
            goto cleanup;

        bool word_matched;
        if (!lex_word(lexer, start, &tokens, &word_matched))
            goto cleanup;

        if (num_matched && !word_matched)
            continue;

        // === ERROR ===

        dynarr_destroy(&tokens);

        if (word_matched)
        {
            *out = lexer_err((Diagnostic){
                .code = DC_002,
                .span = span_new(start, lexer->cursor),
            });
        }
        else
        {
            *out = lexer_err((Diagnostic){
                .code = DC_001,
                .span = span_at(lexer->cursor),
            });
        }

        return true;
    }

    *out = lexer_ok(tokens);
    return true;

cleanup:
    dynarr_destroy(&tokens);
    return false;
}

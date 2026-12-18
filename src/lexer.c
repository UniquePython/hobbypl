#include <string.h>

#include "checkedmath.h"
#include "lexer.h"
#include "token.h"

// === DATA ===

typedef struct PunctRule
{
    const char *text;
    TokenKind kind;

} PunctRule;

#define PUNCT_TABLE_LAST \
    (PunctRule) { .text = NULL, .kind = TK_NONE }

static const PunctRule PUNCT_TABLE[] = {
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
    PUNCT_TABLE_LAST,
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
    const PunctRule *best = NULL;
    size_t best_len = 0;

    for (const PunctRule *rule = PUNCT_TABLE; rule->text != NULL && rule->kind != TK_NONE; rule++)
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
        {
            dynarr_destroy(&tokens);
            return false;
        }

        if (eof)
            break;

        size_t start = lexer->cursor;

        // === PUNCT ===

        bool matched;
        if (!lex_punct(lexer, start, &tokens, &matched))
        {
            dynarr_destroy(&tokens);
            return false;
        }

        if (matched)
            continue;

        // === ERROR: DC_001 ===

        char chr = peek(lexer);

        dynarr_destroy(&tokens);

        *out = lexer_err((Diagnostic){
            .code = DC_001,
            .as.dc001.chr = chr,
        });

        return true;
    }

    *out = lexer_ok(tokens);
    return true;
}

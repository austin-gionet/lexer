#ifndef _LEXER_H
#define _LEXER_H

#include "arena.h"
#include "basic.h"
#include "text.h"

#define LEXER_ARRAY_COUNT(array) (sizeof(array) / sizeof(*(array)))

#define TOKEN_TYPES \
    X(TOKEN_END_OF_FILE) \
    X(TOKEN_INVALID) \
    X(TOKEN_IDENTIFIER) \
    X(TOKEN_WHOLE) \
    X(TOKEN_BOOLEAN) \
    X(TOKEN_STRING) \
    X(TOKEN_PLUS) \
    X(TOKEN_MINUS) \
    X(TOKEN_ASTERISK) \
    X(TOKEN_SLASH) \
    X(TOKEN_PERIOD) \
    X(TOKEN_COMMA) \
    X(TOKEN_COLON) \
    X(TOKEN_SEMICOLON) \
    X(TOKEN_OPEN_BRACKET) \
    X(TOKEN_CLOSE_BRACKET) \
    X(TOKEN_OPEN_SQUARE_BRACKET) \
    X(TOKEN_CLOSE_SQUARE_BRACKET) \
    X(TOKEN_OPEN_CURLY_BRACKET) \
    X(TOKEN_CLOSE_CURLY_BRACKET) \
    X(TOKEN_EQUALS) \
    X(TOKEN_LESS) \
    X(TOKEN_GREATER) \
    X(TOKEN_EQUALS_EQUALS) \
    X(TOKEN_LESS_EQUALS) \
    X(TOKEN_GREATER_EQUALS) \
    X(TOKEN_NOT) \
    X(TOKEN_AND) \
    X(TOKEN_OR) \
    X(TOKEN_XOR)

typedef enum {
#define X(type) type, 
    TOKEN_TYPES
#undef X
} Token_Type;

typedef struct {
    Token_Type type;

    union {
        String identifier;

        int whole;
        int boolean;
        String string;
    };
} Token;

typedef struct {
    Token token;
    String string;
} Token_Pair;

typedef struct {
    String source;
    int position;
} Lexer;

static inline Lexer lexer_new(String source) {
    return (Lexer) {
        .source = source,
        .position = 0,
    };
}

static inline Token lexer_next(Lexer *lexer, Arena *arena) {
    String view = string_chop_left(lexer->source, lexer->position);
    view = string_strip_left(view);

    if (view.count <= 0) {
        lexer->position = view.data - lexer->source.data;
        return (Token) {.type = TOKEN_END_OF_FILE};
    }

    static const Token_Pair SYMBOL_PAIRS[] = {
        {{.type = TOKEN_PLUS}, STRING_LITERAL("+")},
        {{.type = TOKEN_MINUS}, STRING_LITERAL("-")},
        {{.type = TOKEN_ASTERISK}, STRING_LITERAL("*")},
        {{.type = TOKEN_SLASH}, STRING_LITERAL("/")},

        {{.type = TOKEN_PERIOD}, STRING_LITERAL(".")},
        {{.type = TOKEN_COMMA}, STRING_LITERAL(",")},
        {{.type = TOKEN_COLON}, STRING_LITERAL(":")},
        {{.type = TOKEN_SEMICOLON}, STRING_LITERAL(";")},

        {{.type = TOKEN_OPEN_BRACKET}, STRING_LITERAL("(")},
        {{.type = TOKEN_CLOSE_BRACKET}, STRING_LITERAL(")")},
        {{.type = TOKEN_OPEN_SQUARE_BRACKET}, STRING_LITERAL("[")},
        {{.type = TOKEN_CLOSE_SQUARE_BRACKET}, STRING_LITERAL("]")},
        {{.type = TOKEN_OPEN_CURLY_BRACKET}, STRING_LITERAL("{")},
        {{.type = TOKEN_CLOSE_CURLY_BRACKET}, STRING_LITERAL("}")},

        {{.type = TOKEN_EQUALS}, STRING_LITERAL("=")},
        {{.type = TOKEN_LESS}, STRING_LITERAL("<")},
        {{.type = TOKEN_GREATER}, STRING_LITERAL(">")},
        {{.type = TOKEN_EQUALS_EQUALS}, STRING_LITERAL("==")},
        {{.type = TOKEN_LESS_EQUALS}, STRING_LITERAL("<=")},
        {{.type = TOKEN_GREATER_EQUALS}, STRING_LITERAL(">=")},
    };

    int pair_hit = -1;
    int pair_count = 0;

    for (int i = 0; i < (int)LEXER_ARRAY_COUNT(SYMBOL_PAIRS); i++) {
        Token_Pair pair = SYMBOL_PAIRS[i];

        if (pair.string.count > pair_count) if (string_starts_with(view, pair.string)) {
            pair_hit = i;
            pair_count = pair.string.count;
        }
    }

    if (pair_hit >= 0) {
        Token_Pair pair = SYMBOL_PAIRS[pair_hit];
        view = string_chop_left(view, pair.string.count);
        lexer->position = view.data - lexer->source.data;
        return pair.token;
    }

    
    if (is_digit(view.data[0])) {
        int count = 0;
        for (; is_digit(view.data[count]) && count < view.count; count++) {}
        
        int whole = 0;
        int factor = 1;
        for (int i = count - 1; i >= 0; i--) {
            whole += factor * (view.data[i] - '0');
            factor *= 10;
        }

        view = string_chop_left(view, count);
        lexer->position = view.data - lexer->source.data;
        return (Token) {
            .type = TOKEN_WHOLE,
            .whole = whole,
        };
    }

    if (view.data[0] == '"') {
        view = string_chop_left(view, 1);

        int escaped_count = 0;
        for (; escaped_count < view.count; escaped_count++) {
            if (view.data[escaped_count] == '\n') break;

            if (view.data[escaped_count] == '\\') {
                escaped_count++;
                continue;
            }

            if (view.data[escaped_count] == '"') break;
        }

        if (escaped_count >= view.count) {
            lexer->position = lexer->source.count;
            return (Token) {.type = TOKEN_INVALID};
        }

        if (view.data[escaped_count] == '\n') {
            view = string_chop_left(view, escaped_count + 1);
            lexer->position = view.data - lexer->source.data;
            return (Token) {.type = TOKEN_INVALID};
        }

        const char *escaped_data = view.data;

        view = string_chop_left(view, escaped_count + 1);
        lexer->position = view.data - lexer->source.data;

        int count = 0;
        for (int i = 0; i < escaped_count; i++) {
            count++;

            if (escaped_data[i] == '\\') {
                i++;
                continue;
            }
        }

        count = 0;
        char *data = arena_alloc(arena, count);
        for (int i = 0; i < escaped_count; i++) {
            if (escaped_data[i] == '\\') i++;
            data[count++] = escaped_data[i];
        }

        return (Token) {
            .type = TOKEN_STRING,
            .string = (String) {data, count},
        };
    }

    static const Token_Pair KEYWORD_PAIRS[] = {
        {{.type = TOKEN_BOOLEAN, .boolean = 1}, STRING_LITERAL("true")},
        {{.type = TOKEN_BOOLEAN, .boolean = 0}, STRING_LITERAL("false")},

        {{.type = TOKEN_NOT}, STRING_LITERAL("not")},
        {{.type = TOKEN_AND}, STRING_LITERAL("and")},
        {{.type = TOKEN_OR}, STRING_LITERAL("or")},
        {{.type = TOKEN_XOR}, STRING_LITERAL("xor")},
    };

    if (is_letter(view.data[0]) || view.data[0] == '_') {
        int count = 0;
        for (; (is_alphanumeric(view.data[count]) || view.data[count] == '_') && count < view.count; count++) {}

        String string = {view.data, count};

        view = string_chop_left(view, count);
        lexer->position = view.data - lexer->source.data;
        
        for (int i = 0; i < (int)LEXER_ARRAY_COUNT(KEYWORD_PAIRS); i++) {
            Token_Pair pair = KEYWORD_PAIRS[i];
            if (string_equal(string, pair.string)) {
                return pair.token;
            }
        }

        char *data = arena_alloc(arena, count);
        copy(data, string.data, count);
        return (Token) {
            .type = TOKEN_IDENTIFIER,
            .identifier = (String) {data, count},
        };
    }

    view = string_chop_left(view, 1);
    lexer->position = view.data - lexer->source.data;
    return (Token) {.type = TOKEN_INVALID};
}

static inline void token_print(Token token) {
    // TODO: Update the array when new tokens are added.
    static const String TOKEN_TYPE_STRINGS[] = {
#define X(type) [type] = STRING_LITERAL(#type), 
        TOKEN_TYPES
#undef X
    };
    String string = TOKEN_TYPE_STRINGS[token.type];
    switch (token.type) {
    case TOKEN_IDENTIFIER:
        print("{s} {s}\n",
            string.data, string.count,
            token.identifier.data, token.identifier.count);
        break;
    case TOKEN_WHOLE:
        print("{s} {i}\n",
            string.data, string.count,
            token.whole);
        break;
    case TOKEN_BOOLEAN:
        print("{s} {b}\n",
            string.data, string.count,
            token.boolean);
        break;
    case TOKEN_STRING:
        print("{s} \"{s}\"\n",
            string.data, string.count,
            token.string.data, token.string.count);
        break;
    default:
        print("{s}\n", string.data, string.count);
        break;
    }
}

#endif // _LEXER_H

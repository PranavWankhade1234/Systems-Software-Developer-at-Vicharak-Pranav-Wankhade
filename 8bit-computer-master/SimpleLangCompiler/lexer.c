#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_TOKEN_LEN 64

typedef enum {
    TOKEN_INT,
    TOKEN_IF,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_ASSIGN,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_EQUAL,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_LBRACE,
    TOKEN_RBRACE,
    TOKEN_SEMICOLON,
    TOKEN_EOF,
    TOKEN_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char text[MAX_TOKEN_LEN];
} Token;

FILE *source;

void initLexer(FILE *file) {
    source = file;
}

void getNextToken(Token *token) {
    int c;

    while ((c = fgetc(source)) != EOF) {
        if (isspace(c)) continue;

        /* Identifier or keyword */
        if (isalpha(c)) {
            int len = 0;
            token->text[len++] = c;

            while (isalnum(c = fgetc(source))) {
                if (len < MAX_TOKEN_LEN - 1)
                    token->text[len++] = c;
            }
            ungetc(c, source);
            token->text[len] = '\0';

            if (strcmp(token->text, "int") == 0)
                token->type = TOKEN_INT;
            else if (strcmp(token->text, "if") == 0)
                token->type = TOKEN_IF;
            else
                token->type = TOKEN_IDENTIFIER;
            return;
        }

        /* Number */
        if (isdigit(c)) {
            int len = 0;
            token->text[len++] = c;

            while (isdigit(c = fgetc(source))) {
                if (len < MAX_TOKEN_LEN - 1)
                    token->text[len++] = c;
            }
            ungetc(c, source);
            token->text[len] = '\0';
            token->type = TOKEN_NUMBER;
            return;
        }

        /* Symbols */
        switch (c) {
            case '=':
                if ((c = fgetc(source)) == '=') {
                    token->type = TOKEN_EQUAL;
                    strcpy(token->text, "==");
                } else {
                    ungetc(c, source);
                    token->type = TOKEN_ASSIGN;
                    strcpy(token->text, "=");
                }
                return;
            case '+': token->type = TOKEN_PLUS; strcpy(token->text, "+"); return;
            case '-': token->type = TOKEN_MINUS; strcpy(token->text, "-"); return;
            case '(': token->type = TOKEN_LPAREN; strcpy(token->text, "("); return;
            case ')': token->type = TOKEN_RPAREN; strcpy(token->text, ")"); return;
            case '{': token->type = TOKEN_LBRACE; strcpy(token->text, "{"); return;
            case '}': token->type = TOKEN_RBRACE; strcpy(token->text, "}"); return;
            case ';': token->type = TOKEN_SEMICOLON; strcpy(token->text, ";"); return;
            default:
                token->type = TOKEN_UNKNOWN;
                token->text[0] = c;
                token->text[1] = '\0';
                return;
        }
    }

    token->type = TOKEN_EOF;
    token->text[0] = '\0';
}

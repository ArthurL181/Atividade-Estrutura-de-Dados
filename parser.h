#ifndef PARSER_H
#define PARSER_H

typedef enum {
    TOKEN_STRING,
    TOKEN_PERCENT,
    TOKEN_HTML,
    TOKEN_CHAR
} TokenType;

typedef struct {
    char value[100];
    TokenType type;
} Token;

typedef struct {
    Token tokens[100];
    int count;
} TokenList;

TokenList parse_line(const char *line);

#endif
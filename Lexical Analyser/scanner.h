/*
 * scanner.h
 * Header file for C Language Lexical Analyzer (Scanner)
 */

#ifndef SCANNER_H
#define SCANNER_H

#include <stdbool.h>

// Token type enumeration
typedef enum {
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_OPERATOR,
    TOKEN_NUMERIC_CONSTANT,
    TOKEN_CHARACTER_CONSTANT,
    TOKEN_STRING_LITERAL,
    TOKEN_SPECIAL_CHARACTER,
    TOKEN_COMMENT,
    TOKEN_WHITESPACE,
    TOKEN_NEWLINE,
    TOKEN_EOF,
    TOKEN_UNKNOWN
} TokenType;

// Token structure
typedef struct {
    TokenType type;
    char value[256];
    int line;
    int column;
} Token;

// Scanner structure
typedef struct {
    char* source;
    int position;
    int line;
    int column;
    int length;
} Scanner;

void init_scanner(Scanner* scanner, const char* source);
void free_scanner(Scanner* scanner);
Token scan_token(Scanner* scanner);
Token* scan_all_tokens(Scanner* scanner, int* token_count);
void print_token(Token token);
const char* token_type_to_string(TokenType type);

#endif // SCANNER_H


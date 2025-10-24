#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scanner.h"

// Keywords
const char* keywords[] = {
    "auto","break","case","char","const","continue","default","do",
    "double","else","enum","extern","float","for","goto","if",
    "int","long","register","return","short","signed","sizeof","static",
    "struct","switch","typedef","union","unsigned","void","volatile","while"
};
const int NUM_KEYWORDS = 32;

void init_scanner(Scanner* s, const char* src) {
    s->source = strdup(src);
    s->position = 0;
    s->line = 1;
    s->column = 1;
    s->length = strlen(src);
}

void free_scanner(Scanner* s) {
    if (s->source) {
        free(s->source);
        s->source = NULL;
    }
}

char peek(Scanner* s, int offset) {
    int pos = s->position + offset;
    if (pos >= s->length) return '\0';
    return s->source[pos];
}

char advance(Scanner* s) {
    if (s->position >= s->length) return '\0';
    char ch = s->source[s->position++];
    if (ch == '\n') { s->line++; s->column = 1; }
    else s->column++;
    return ch;
}

bool is_keyword(const char* str) {
    for (int i = 0; i < NUM_KEYWORDS; i++)
        if (strcmp(str, keywords[i]) == 0) return true;
    return false;
}

Token scan_identifier_or_keyword(Scanner* s) {
    Token t = {.line = s->line, .column = s->column};
    int i = 0;
    while (isalnum(peek(s, 0)) || peek(s, 0) == '_')
        t.value[i++] = advance(s);
    t.value[i] = '\0';
    t.type = is_keyword(t.value) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER;
    return t;
}

Token scan_number(Scanner* s) {
    Token t = {.type = TOKEN_NUMERIC_CONSTANT, .line = s->line, .column = s->column};
    int i = 0;
    while (isalnum(peek(s, 0)) || peek(s, 0) == '.' || peek(s, 0) == 'x' || peek(s, 0) == 'X')
        t.value[i++] = advance(s);
    t.value[i] = '\0';
    return t;
}

Token scan_string_literal(Scanner* s) {
    Token t = {.type = TOKEN_STRING_LITERAL, .line = s->line, .column = s->column};
    int i = 0;
    t.value[i++] = advance(s);
    while (peek(s, 0) && peek(s, 0) != '"' && peek(s, 0) != '\n') {
        if (peek(s, 0) == '\\') t.value[i++] = advance(s);
        t.value[i++] = advance(s);
    }
    if (peek(s, 0) == '"') t.value[i++] = advance(s);
    t.value[i] = '\0';
    return t;
}

Token scan_character_constant(Scanner* s) {
    Token t = {.type = TOKEN_CHARACTER_CONSTANT, .line = s->line, .column = s->column};
    int i = 0;
    t.value[i++] = advance(s);
    while (peek(s, 0) && peek(s, 0) != '\'' && peek(s, 0) != '\n') {
        if (peek(s, 0) == '\\') t.value[i++] = advance(s);
        t.value[i++] = advance(s);
    }
    if (peek(s, 0) == '\'') t.value[i++] = advance(s);
    t.value[i] = '\0';
    return t;
}

Token scan_comment(Scanner* s) {
    Token t = {.type = TOKEN_COMMENT, .line = s->line, .column = s->column};
    int i = 0;
    if (peek(s, 1) == '/') {
        while (peek(s, 0) != '\n' && peek(s, 0) != '\0')
            t.value[i++] = advance(s);
    } else if (peek(s, 1) == '*') {
        t.value[i++] = advance(s);
        t.value[i++] = advance(s);
        while (peek(s, 0) && !(peek(s, 0) == '*' && peek(s, 1) == '/'))
            t.value[i++] = advance(s);
        if (peek(s, 0)) { t.value[i++] = advance(s); t.value[i++] = advance(s); }
    }
    t.value[i] = '\0';
    return t;
}

Token scan_operator(Scanner* s) {
    Token t = {.type = TOKEN_OPERATOR, .line = s->line, .column = s->column};
    int i = 0;
    char c = peek(s, 0), n = peek(s, 1);
    if ((c == '=' && n == '=') || (c == '!' && n == '=') ||
        (c == '<' && n == '=') || (c == '>' && n == '=') ||
        (c == '&' && n == '&') || (c == '|' && n == '|') ||
        (c == '-' && n == '>')) {
        t.value[i++] = advance(s);
        t.value[i++] = advance(s);
    } else {
        t.value[i++] = advance(s);
    }
    t.value[i] = '\0';
    return t;
}

Token scan_token(Scanner* s) {
    Token t = {.line = s->line, .column = s->column};
    if (s->position >= s->length) { t.type = TOKEN_EOF; strcpy(t.value, "EOF"); return t; }
    char c = peek(s, 0);
    if (c == '\n') { t.type = TOKEN_NEWLINE; t.value[0] = advance(s); t.value[1] = '\0'; return t; }
    if (isspace(c)) { t.type = TOKEN_WHITESPACE; int i=0; while(isspace(peek(s,0)) && peek(s,0)!='\n') t.value[i++]=advance(s); t.value[i]='\0'; return t; }
    if (isalpha(c) || c == '_') return scan_identifier_or_keyword(s);
    if (isdigit(c)) return scan_number(s);
    if (c == '"') return scan_string_literal(s);
    if (c == '\'') return scan_character_constant(s);
    if (c == '/' && (peek(s,1)=='/' || peek(s,1)=='*')) return scan_comment(s);
    if (strchr("+-*/%=&|!<>~", c)) return scan_operator(s);
    if (strchr("(){}[];,:.", c)) { t.type = TOKEN_SPECIAL_CHARACTER; t.value[0] = advance(s); t.value[1] = '\0'; return t; }
    t.type = TOKEN_UNKNOWN; t.value[0] = advance(s); t.value[1] = '\0'; return t;
}

Token* scan_all_tokens(Scanner* s, int* token_count) {
    Token* tokens = malloc(sizeof(Token) * 1024);
    int count = 0;
    Token t;
    do {
        t = scan_token(s);
        tokens[count++] = t;
    } while (t.type != TOKEN_EOF);
    *token_count = count;
    return tokens;
}

const char* token_type_to_string(TokenType type) {
    switch (type) {
        case TOKEN_KEYWORD: return "KEYWORD";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_OPERATOR: return "OPERATOR";
        case TOKEN_NUMERIC_CONSTANT: return "NUMERIC_CONSTANT";
        case TOKEN_CHARACTER_CONSTANT: return "CHARACTER_CONSTANT";
        case TOKEN_STRING_LITERAL: return "STRING_LITERAL";
        case TOKEN_SPECIAL_CHARACTER: return "SPECIAL_CHARACTER";
        case TOKEN_COMMENT: return "COMMENT";
        case TOKEN_WHITESPACE: return "WHITESPACE";
        case TOKEN_NEWLINE: return "NEWLINE";
        case TOKEN_EOF: return "EOF";
        default: return "UNKNOWN";
    }
}

void print_token(Token t) {
    if (t.type == TOKEN_WHITESPACE || t.type == TOKEN_NEWLINE || t.type == TOKEN_EOF)
        return;
    printf("<%s, %s>\n", token_type_to_string(t.type), t.value);
}


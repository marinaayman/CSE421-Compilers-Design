/*
 * main.c - C Language Scanner (One Token per Line)
 * 
 * Compile: gcc scanner.c main.c -o scanner
 * Run:     ./scanner <source_file.c>
 */

#include <stdio.h>
#include <stdlib.h>
#include "scanner.h"

char* read_file(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = malloc(size + 1);
    fread(buf, 1, size, f);
    buf[size] = '\0';
    fclose(f);
    return buf;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <source_file.c>\n", argv[0]);
        return 1;
    }

    char* source = read_file(argv[1]);
    if (!source) return 1;

    Scanner scanner;
    init_scanner(&scanner, source);

    int count;
    Token* tokens = scan_all_tokens(&scanner, &count);

    for (int i = 0; i < count; i++)
        print_token(tokens[i]);

    free(tokens);
    free_scanner(&scanner);
    free(source);
    return 0;
}


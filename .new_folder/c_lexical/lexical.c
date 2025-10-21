#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BUFFER_SIZE 100

const char *language_keywords[] = {
    "int", "float", "char", "if", "else", 
    "while", "for", "return", "void", "main"
};

int check_keyword(const char *token) {
    for (int i = 0; i < sizeof(language_keywords)/sizeof(language_keywords[0]); i++) {
        if (strcmp(language_keywords[i], token) == 0) return 1;
    }
    return 0;
}

int is_symbol(char c) {
    return strchr(";,.(){}", c) != NULL;
}

int is_op(char c) {
    return strchr("+-*/%=<>!&|", c) != NULL;
}

void process_file(FILE *src) {
    char current, token[BUFFER_SIZE];
    int pos;

    while ((current = fgetc(src)) != EOF) {
        if (isspace(current)) continue;

        if (current == '/') {
            char next = fgetc(src);
            if (next == '/') {
                while ((current = fgetc(src)) != '\n' && current != EOF);
                continue;
            } else if (next == '*') {
                while (1) {
                    current = fgetc(src);
                    if (current == '*' && fgetc(src) == '/') break;
                }
                continue;
            } else {
                ungetc(next, src);
            }
        }

        if (isalpha(current) || current == '_') {
            pos = 0;
            token[pos++] = current;
            while (isalnum(current = fgetc(src)) || current == '_')
                token[pos++] = current;
            token[pos] = '\0';
            ungetc(current, src);

            printf("%s : %s\n", check_keyword(token) ? "Keyword" : "Identifier", token);
        }
        else if (isdigit(current)) {
            pos = 0;
            token[pos++] = current;
            while (isdigit(current = fgetc(src)))
                token[pos++] = current;
            token[pos] = '\0';
            ungetc(current, src);
            printf("Number : %s\n", token);
        }
        else if (is_op(current)) {
            char op[3] = {current, '\0'};
            op[1] = fgetc(src);

            if ((op[0] == '=' && op[1] == '=') ||
                (op[0] == '!' && op[1] == '=') ||
                (op[0] == '<' && op[1] == '=') ||
                (op[0] == '>' && op[1] == '=')) {
                printf("Operator : %s\n", op);
            } else {
                ungetc(op[1], src);
                printf("Operator : %c\n", op[0]);
            }
        }
        else if (is_symbol(current)) {
            printf("Symbol : %c\n", current);
        }
        else {
            printf("Unknown : %c\n", current);
        }
    }
}

int main() {
    FILE *source_code = fopen("input.txt", "r");
    if (!source_code) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    process_file(source_code);
    fclose(source_code);
    return 0;
}
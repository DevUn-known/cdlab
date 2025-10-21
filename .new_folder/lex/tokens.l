%{
#include <stdio.h>
#include <string.h>

void print_token(const char* type, const char* text) {
    printf("%s: %s\n", type, text);
}
%}

%option noyywrap

%%

"if"|"else"|"while"|"return"         { print_token("KEYWORD", yytext); }
[0-9]+                               { print_token("NUMBER", yytext); }
[a-zA-Z_][a-zA-Z0-9_]*               { print_token("IDENTIFIER", yytext); }
[+\-*/=]                             { print_token("OPERATOR", yytext); }
[(){};]                              { print_token("PUNCTUATION", yytext); }

"//".*                               { /* Ignore single-line comments */ }
"/*"([^*]|\*+[^*/])*\*+"/"           { /* Ignore multi-line comments */ }

[ \t\n]+                             { /* Ignore whitespace */ }
.                                    { print_token("UNKNOWN", yytext); }

%%

int main(void) {
    printf("Enter code (Ctrl+D to end input):\n");
    yylex();
    return 0;
}

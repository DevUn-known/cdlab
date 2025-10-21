%{
#include <stdio.h>

int vowel_count = 0;
int consonant_count = 0;
%}

%%

[aAeEiIoOuU]       { vowel_count++; }
[b-df-hj-np-tv-zB-DF-HJ-NP-TV-Z] { consonant_count++; }
.|\n               { /* ignore other characters */ }

%%

int main(void) {
    printf("Enter text (Ctrl+D to end input on Unix/Linux or Ctrl+Z on Windows):\n");
    yylex();
    printf("\nVowels: %d\n", vowel_count);
    printf("Consonants: %d\n", consonant_count);
    return 0;
}

int yywrap(void) {
    return 1;
}

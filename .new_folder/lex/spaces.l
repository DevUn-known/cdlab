%{
#include <stdio.h>

// Counters
int tab_count = 0;
int newline_count = 0;
int space_count = 0;
int special_count = 0;
%}

%option noyywrap

%%

"//".*                               { /* Ignore single-line comments */ }
"/*"([^*]|\*+[^*/])*\*+"/"           { /* Ignore multi-line comments */ }

"\t"                                 { tab_count++; }
"\n"                                 { newline_count++; }
" "                                  { space_count++; }
[@#\$!%^&\[\]<>|~?]                  { special_count++; }

.                                    { /* Ignore all other characters */ }

%%

int main(void) {
    printf("Enter text/code (Ctrl+D to finish):\n");
    yylex();

    printf("\n--- Character Counts ---\n");
    printf("Tabs: %d\n", tab_count);
    printf("Newlines: %d\n", newline_count);
    printf("Spaces: %d\n", space_count);
    printf("Special characters: %d\n", special_count);

    return 0;
}

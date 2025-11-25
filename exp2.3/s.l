%{
#include <stdio.h>

int tab_count = 0;
int line_count = 0;
int space_count = 0;
int special_count = 0;
%}

%%

\t         { tab_count++; }
\n         { line_count++; }
[ ]        { space_count++; }
[^a-zA-Z0-9 \t\n]  { special_count++; }

.|\n       { /* Ignore other characters */ }

%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter input (Ctrl+D to end):\n");
    yylex();

    printf("Number of lines: %d\n", line_count);
    printf("Number of tabs: %d\n", tab_count);
    printf("Number of spaces: %d\n", space_count);
    printf("Number of special characters: %d\n", special_count);

    return 0;
}


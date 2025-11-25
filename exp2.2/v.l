%{
#include <stdio.h>

int vowel_count = 0;
int consonant_count = 0;
%}

%%

[aAeEiIoOuU]        { vowel_count++; }
[b-df-hj-np-tv-zB-DF-HJ-NP-TV-Z]   { consonant_count++; }
.|\n                { /* Ignore all other characters */ }

%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter input text (Ctrl+D to end):\n");
    yylex();
    printf("Number of vowels: %d\n", vowel_count);
    printf("Number of consonants: %d\n", consonant_count);
    return 0;
}


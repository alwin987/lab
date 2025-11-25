#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 20

char production[MAX][MAX]; 
char firstSet[MAX][MAX];
char followSet[MAX][MAX];
int n;

void findFirst(char *result, char c);
void findFollow(char *result, char c);
void addToResultSet(char *result, char c);

int main() {
    int i;
    char result[MAX];

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions (like E=E+T or E=T):\n");
    for (i = 0; i < n; i++) {
        scanf("%s", production[i]);
    }

    printf("\nFIRST sets:\n");
    for (i = 0; i < n; i++) {
        char nonTerminal = production[i][0];
        strcpy(result, "");
        findFirst(result, nonTerminal);
        printf("FIRST(%c) = { %s }\n", nonTerminal, result);
        strcpy(firstSet[i], result);
    }

    printf("\nFOLLOW sets:\n");
    for (i = 0; i < n; i++) {
        char nonTerminal = production[i][0];
        strcpy(result, "");
        findFollow(result, nonTerminal);
        printf("FOLLOW(%c) = { %s }\n", nonTerminal, result);
        strcpy(followSet[i], result);
    }

    return 0;
}

void addToResultSet(char *result, char c) {
    int k;
    for (k = 0; result[k] != '\0'; k++) {
        if (result[k] == c) return;
    }
    int len = strlen(result);
    result[len] = c;
    result[len + 1] = '\0';
}

void findFirst(char *result, char c) {
    int i;
    if (!isupper(c)) {
        addToResultSet(result, c);
        return;
    }
    for (i = 0; i < n; i++) {
        if (production[i][0] == c) {
            if (production[i][2] == '#') {
                addToResultSet(result, '#');
            } else if (!isupper(production[i][2])) {
                addToResultSet(result, production[i][2]);
            } else {
                findFirst(result, production[i][2]);
            }
        }
    }
}

void findFollow(char *result, char c) {
    int i, j;
    if (production[0][0] == c) {
        addToResultSet(result, '$');
    }
    for (i = 0; i < n; i++) {
        for (j = 2; production[i][j] != '\0'; j++) {
            if (production[i][j] == c) {
                if (production[i][j + 1] != '\0') {
                    if (!isupper(production[i][j + 1])) {
                        addToResultSet(result, production[i][j + 1]);
                    } else {
                        char temp[MAX] = "";
                        findFirst(temp, production[i][j + 1]);
                        int k;
                        for (k = 0; temp[k] != '\0'; k++) {
                            if (temp[k] != '#')
                                addToResultSet(result, temp[k]);
                            else
                                findFollow(result, production[i][0]);
                        }
                    }
                } else if (production[i][0] != c) {
                    findFollow(result, production[i][0]);
                }
            }
        }
    }
}

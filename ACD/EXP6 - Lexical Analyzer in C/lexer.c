#include <stdio.h>
#include <string.h>
#include <ctype.h>

char *keywords[] = {"int", "float", "char", "if", "else", "while", "for", "return", "void", "ALLOW", "DENY"};

int isKeyword(char s[])
{
    for (int i = 0; i < 11; i++)
        if (strcmp(s, keywords[i]) == 0) return 1;
    return 0;
}

int main()
{
    char in[100], tok[50];
    int i = 0, j;

    printf("Enter a source statement:\n");
    fgets(in, sizeof(in), stdin);

    while (in[i] != '\0') {
        if (isalpha(in[i]) || in[i] == '_') {             /* keyword or identifier */
            j = 0;
            while (isalnum(in[i]) || in[i] == '_') tok[j++] = in[i++];
            tok[j] = '\0';
            printf("%s\t:\t%s\n", tok, isKeyword(tok) ? "Keyword" : "Identifier");
        }
        else if (isdigit(in[i])) {                        /* literal */
            j = 0;
            while (isdigit(in[i])) tok[j++] = in[i++];
            tok[j] = '\0';
            printf("%s\t:\tLiteral\n", tok);
        }
        else if (strchr("=<>!", in[i]) && in[i+1] == '=') {   /* ==  <=  >=  != */
            printf("%c%c\t:\tOperator\n", in[i], in[i+1]);
            i += 2;
        }
        else if (strchr("+-*/=%<>", in[i])) {             /* single-character operator */
            printf("%c\t:\tOperator\n", in[i++]);
        }
        else if (strchr("(){}[],;", in[i])) {             /* special symbol */
            printf("%c\t:\tSpecial Symbol\n", in[i++]);
        }
        else i++;                                         /* skip spaces and others */
    }
    return 0;
}

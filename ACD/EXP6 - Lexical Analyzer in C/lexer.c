/* Experiment 6: Lexical Analyzer in C
   Reads one source statement (or several lines) and prints each token with its type.
   Handles: keywords, identifiers (letters, digits, underscore), integer and float
   literals, string and character literals, multi-character operators (== != <= >= ++ -- && || etc.),
   single-character operators, special symbols/delimiters, and skips white space and comments. */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static const char *keywords[] = {
    "int", "float", "char", "double", "void", "if", "else", "while",
    "for", "do", "return", "break", "continue", "switch", "case", "default",
    "ALLOW", "DENY"
};
#define NKEYWORDS (sizeof(keywords) / sizeof(keywords[0]))

static int isKeyword(const char *s)
{
    for (size_t i = 0; i < NKEYWORDS; i++)
        if (strcmp(s, keywords[i]) == 0) return 1;
    return 0;
}

int main(void)
{
    char src[2000] = "", line[500];
    printf("Enter source code (end input with an empty line):\n");
    while (fgets(line, sizeof line, stdin) && line[0] != '\n') {
        if (strlen(src) + strlen(line) < sizeof src) strcat(src, line);
    }

    const char *two[] = {"==", "!=", "<=", ">=", "&&", "||", "++", "--", "+=", "-=", "*=", "/="};
    int i = 0, n = (int)strlen(src);
    char tok[200];

    printf("\n%-14s : %s\n--------------------------------\n", "Lexeme", "Token");
    while (i < n) {
        char c = src[i];
        if (isspace((unsigned char)c)) { i++; continue; }                 /* white space */
        if (c == '/' && src[i+1] == '/') {                                /* // comment */
            while (i < n && src[i] != '\n') i++;
            continue;
        }
        if (c == '/' && src[i+1] == '*') {                                /* block comment */
            i += 2;
            while (i < n && !(src[i] == '*' && src[i+1] == '/')) i++;
            i += 2;
            continue;
        }
        if (isalpha((unsigned char)c) || c == '_') {                      /* word */
            int j = 0;
            while (isalnum((unsigned char)src[i]) || src[i] == '_') tok[j++] = src[i++];
            tok[j] = '\0';
            printf("%-14s : %s\n", tok, isKeyword(tok) ? "Keyword" : "Identifier");
        } else if (isdigit((unsigned char)c)) {                           /* number */
            int j = 0, dot = 0;
            while (isdigit((unsigned char)src[i]) || (src[i] == '.' && !dot && isdigit((unsigned char)src[i+1]))) {
                if (src[i] == '.') dot = 1;
                tok[j++] = src[i++];
            }
            tok[j] = '\0';
            printf("%-14s : %s\n", tok, dot ? "Literal (float)" : "Literal (integer)");
        } else if (c == '"' || c == '\'') {                               /* string / char literal */
            char q = c; int j = 0;
            tok[j++] = src[i++];
            while (i < n && src[i] != q && src[i] != '\n') tok[j++] = src[i++];
            if (i < n && src[i] == q) tok[j++] = src[i++];
            tok[j] = '\0';
            printf("%-14s : %s\n", tok, q == '"' ? "Literal (string)" : "Literal (char)");
        } else {
            int matched = 0;
            for (size_t k = 0; k < sizeof two / sizeof two[0]; k++)
                if (src[i] == two[k][0] && src[i+1] == two[k][1]) {
                    printf("%-14s : Operator\n", two[k]);
                    i += 2; matched = 1; break;
                }
            if (matched) continue;
            if (strchr("+-*/=%<>!&|^~", c))   printf("%-14c : Operator\n", c);
            else if (strchr("(){}[],;:", c))  printf("%-14c : Special Symbol\n", c);
            else                              printf("%-14c : Unknown character\n", c);
            i++;
        }
    }
    return 0;
}

%{
/* Experiment 9: Lexical analyzer using Lex (Flex).
   Scans a C-like source file, ignores white space and comments, classifies every token
   and prints the token stream (line number, token class, token code, lexeme). */
#include <stdio.h>
#include <string.h>

enum { T_KEYWORD = 1, T_IDENTIFIER, T_INTEGER, T_FLOAT, T_STRING, T_CHAR,
       T_OPERATOR, T_DELIMITER, T_PREPROCESSOR, T_ERROR };

static const char *tname[] = {"", "KEYWORD", "IDENTIFIER", "INTEGER", "FLOAT", "STRING",
                              "CHAR", "OPERATOR", "DELIMITER", "PREPROCESSOR", "ERROR"};
static int count[11];

static void emit(int t)
{
    count[t]++;
    printf("%-5d %-13s %-4d %s\n", yylineno, tname[t], t, yytext);
}
%}

%option noyywrap yylineno

DIGIT    [0-9]
LETTER   [A-Za-z_]
ID       {LETTER}({LETTER}|{DIGIT})*
INT      {DIGIT}+
FLOAT    {DIGIT}+"."{DIGIT}+([eE][+-]?{DIGIT}+)?

%%

[ \t\r\n]+                          { /* ignore white space */ }
"//".*                              { /* ignore single-line comment */ }
"/*"([^*]|\*+[^*/])*\*+"/"          { /* ignore multi-line comment */ }
^[ \t]*"#".*                        { emit(T_PREPROCESSOR); }

"int"|"float"|"char"|"double"|"void"|"if"|"else"|"while"|"for"|"do"|"return"|"break"|"continue"|"switch"|"case"|"default"|"struct"|"long"|"short"|"unsigned"|"const"|"static"|"sizeof" { emit(T_KEYWORD); }

{ID}                                { emit(T_IDENTIFIER); }
{FLOAT}                             { emit(T_FLOAT); }
{INT}                               { emit(T_INTEGER); }
\"([^"\\\n]|\\.)*\"                 { emit(T_STRING); }
\'([^'\\\n]|\\.)\'                  { emit(T_CHAR); }

"=="|"!="|"<="|">="|"&&"|"||"|"++"|"--"|"+="|"-="|"*="|"/="|"<<"|">>"|"->" { emit(T_OPERATOR); }
[-+*/%=<>!&|^~?:]                   { emit(T_OPERATOR); }
[(){}\[\];,.]                       { emit(T_DELIMITER); }

.                                   { emit(T_ERROR); }

%%

int main(int argc, char *argv[])
{
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) { perror(argv[1]); return 1; }
    }
    printf("%-5s %-13s %-4s %s\n", "LINE", "TOKEN", "CODE", "LEXEME");
    printf("---------------------------------------------\n");
    yylex();
    printf("---------------------------------------------\n");
    printf("Summary: ");
    for (int t = 1; t <= 10; t++) if (count[t]) printf("%s=%d  ", tname[t], count[t]);
    printf("\n");
    return 0;
}

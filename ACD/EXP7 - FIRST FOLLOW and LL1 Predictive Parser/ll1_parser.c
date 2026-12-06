#include <stdio.h>
#include <string.h>

/* Grammar:  E -> T E'     E' -> + T E' | e     T -> id
   Symbols used in the program:  E, X = E', T, i = id, + , $ = end marker */

/* LL(1) table: returns the right side to push, "" for epsilon, NULL for error */
char *table(char top, char in)
{
    if (top == 'E' && in == 'i') return "TX";    /* E  -> T E'    */
    if (top == 'X' && in == '+') return "+TX";   /* E' -> + T E'  */
    if (top == 'X' && in == '$') return "";      /* E' -> epsilon */
    if (top == 'T' && in == 'i') return "i";     /* T  -> id      */
    return NULL;                                 /* no entry = error */
}

int main()
{
    char text[50], in[50], stack[50] = "$E";
    int sp = 2, i = 0, k = 0;

    printf("Grammar:\n E  -> T E'\n E' -> + T E' | e\n T  -> id\n\n");
    printf("FIRST(E)  = { id }\nFIRST(E') = { +, e }\nFIRST(T)  = { id }\n\n");
    printf("FOLLOW(E)  = { $ }\nFOLLOW(E') = { $ }\nFOLLOW(T)  = { +, $ }\n\n");
    printf("LL(1) Parsing Table:\n");
    printf("      id         +           $\n");
    printf(" E    E->TE'\n E'               E'->+TE'    E'->e\n T    T->id\n\n");

    printf("Enter input string (Example: id+id): ");
    scanf("%s", text);

    while (text[k] != '\0') {                         /* "id" becomes the single symbol i */
        if (text[k] == 'i' && text[k+1] == 'd') { in[i++] = 'i'; k += 2; }
        else in[i++] = text[k++];
    }
    in[i] = '$'; in[i+1] = '\0';

    i = 0;
    while (1) {
        char top = stack[sp - 1];
        if (top == '$' && in[i] == '$') { printf("\nString Accepted.\n"); return 0; }
        if (top == in[i]) { sp--; i++; }              /* terminal matches input: pop and move on */
        else {
            char *rhs = table(top, in[i]);            /* non-terminal: use the table */
            if (rhs == NULL) { printf("\nString Rejected.\n"); return 0; }
            sp--;
            for (int j = strlen(rhs) - 1; j >= 0; j--) stack[sp++] = rhs[j];   /* push right side */
        }
    }
}

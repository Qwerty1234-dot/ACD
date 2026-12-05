/* Experiment 7: FIRST/FOLLOW sets and a table-driven LL(1) predictive parser.
   Grammar (single-character symbols are used internally):
       E  -> T E'        written  E -> T e
       E' -> + T E' | #  written  e -> + T e | #      ( # = epsilon )
       T  -> id          written  T -> i              ( i = token "id" )
   Terminals: i (id), +, $ (end marker).  Non-terminals: E, e (E'), T.            */
#include <stdio.h>
#include <string.h>

#define MAXP 10
#define MAXS 20
static const char *lhs = "EeeT";                 /* left side of each production   */
static const char *rhs[] = {"Te", "+Te", "#", "i"};
#define NP 4
static const char NT[] = "EeT";                   /* non-terminals                   */
static const char TERM[] = "i+$";                 /* terminals incl. end marker      */

static int isNT(char c) { return strchr(NT, c) != NULL; }
static const char *show(char c)                   /* printable names */
{
    static char b[2][3]; static int k = 0;
    k ^= 1;
    if (c == 'i') return "id";
    if (c == 'e') return "E'";
    if (c == '#') return "eps";
    b[k][0] = c; b[k][1] = 0; return b[k];
}

static char first[256][MAXS];                     /* first[X] = string of symbols    */
static char follow[256][MAXS];
static int add(char *set, char c)
{
    if (strchr(set, c)) return 0;
    size_t l = strlen(set); set[l] = c; set[l+1] = 0; return 1;
}
static int hasEps(char X) { return strchr(first[(int)X], '#') != NULL; }

/* FIRST of a string of symbols, written into out */
static void firstOfString(const char *s, char *out)
{
    out[0] = 0;
    int allEps = 1;
    for (; *s; s++) {
        if (!isNT(*s)) {                          /* terminal or epsilon */
            if (*s != '#') { add(out, *s); allEps = 0; break; }
            continue;
        }
        for (char *p = first[(int)*s]; *p; p++) if (*p != '#') add(out, *p);
        if (!hasEps(*s)) { allEps = 0; break; }
    }
    if (allEps) add(out, '#');
}

static int table[3][3];                           /* [non-terminal][terminal] -> production index+1 */
static int ntIndex(char c) { return (int)(strchr(NT, c) - NT); }
static int tIndex(char c)  { return (int)(strchr(TERM, c) - TERM); }

int main(void)
{
    char buf[100];
    /* ---- FIRST ---- */
    int changed = 1;
    for (int t = 0; TERM[t]; t++) add(first[(int)TERM[t]], TERM[t]);
    while (changed) {
        changed = 0;
        for (int p = 0; p < NP; p++) {
            firstOfString(rhs[p], buf);
            for (char *q = buf; *q; q++) changed |= add(first[(int)lhs[p]], *q);
        }
    }
    /* ---- FOLLOW ---- */
    add(follow[(int)'E'], '$');
    changed = 1;
    while (changed) {
        changed = 0;
        for (int p = 0; p < NP; p++)
            for (int k = 0; rhs[p][k]; k++) {
                char B = rhs[p][k];
                if (!isNT(B)) continue;
                firstOfString(rhs[p] + k + 1, buf);
                for (char *q = buf; *q; q++) if (*q != '#') changed |= add(follow[(int)B], *q);
                if (strchr(buf, '#'))
                    for (char *q = follow[(int)lhs[p]]; *q; q++) changed |= add(follow[(int)B], *q);
            }
    }
    /* ---- Parsing table ---- */
    int ll1 = 1;
    for (int p = 0; p < NP; p++) {
        firstOfString(rhs[p], buf);
        for (char *q = buf; *q; q++) {
            if (*q == '#') {
                for (char *f = follow[(int)lhs[p]]; *f; f++) {
                    int *cell = &table[ntIndex(lhs[p])][tIndex(*f)];
                    if (*cell) ll1 = 0; *cell = p + 1;
                }
            } else {
                int *cell = &table[ntIndex(lhs[p])][tIndex(*q)];
                if (*cell) ll1 = 0; *cell = p + 1;
            }
        }
    }

    printf("Grammar:\n");
    for (int p = 0; p < NP; p++) {
        printf("  %s ->", show(lhs[p]));
        if (rhs[p][0] == '#') printf(" eps");
        for (const char *s = rhs[p]; *s && *s != '#'; s++) printf(" %s", show(*s));
        printf("\n");
    }
    printf("\nFIRST sets:\n");
    for (int n = 0; NT[n]; n++) {
        printf("  FIRST(%s) = { ", show(NT[n]));
        for (char *q = first[(int)NT[n]]; *q; q++) printf("%s%s", q == first[(int)NT[n]] ? "" : ", ", show(*q));
        printf(" }\n");
    }
    printf("\nFOLLOW sets:\n");
    for (int n = 0; NT[n]; n++) {
        printf("  FOLLOW(%s) = { ", show(NT[n]));
        for (char *q = follow[(int)NT[n]]; *q; q++) printf("%s%s", q == follow[(int)NT[n]] ? "" : ", ", show(*q));
        printf(" }\n");
    }
    printf("\nLL(1) parsing table (%s):\n", ll1 ? "grammar is LL(1)" : "NOT LL(1)");
    printf("  %-6s", "");
    for (int t = 0; TERM[t]; t++) printf("%-14s", TERM[t] == '$' ? "$" : show(TERM[t]));
    printf("\n");
    for (int n = 0; NT[n]; n++) {
        printf("  %-6s", show(NT[n]));
        for (int t = 0; TERM[t]; t++) {
            int p = table[n][t] - 1;
            char cell[30] = "";
            if (p >= 0) {
                strcpy(cell, show(lhs[p])); strcat(cell, "->");
                if (rhs[p][0] == '#') strcat(cell, "eps");
                for (const char *s = rhs[p]; *s && *s != '#'; s++) strcat(cell, show(*s));
            }
            printf("%-14s", cell);
        }
        printf("\n");
    }

    /* ---- Parse input ---- */
    char line[200], in[200];
    printf("\nEnter input string (example: id+id): ");
    if (scanf("%199s", line) != 1) return 1;
    int m = 0;                                    /* convert text to token symbols */
    for (int k = 0; line[k]; ) {
        if (line[k] == 'i' && line[k+1] == 'd') { in[m++] = 'i'; k += 2; }
        else if (line[k] == '+') { in[m++] = '+'; k++; }
        else { in[m++] = line[k++]; }             /* unknown symbol -> will be rejected */
    }
    in[m++] = '$'; in[m] = 0;

    char stack[100]; int sp = 0, ip = 0, ok = 1;
    stack[sp++] = '$'; stack[sp++] = 'E';
    printf("\n%-18s %-14s %s\n", "STACK", "INPUT", "ACTION");
    while (sp > 0) {
        char st[100] = ""; for (int k = sp - 1; k >= 0; k--) strcat(st, show(stack[k]));
        char rest[100] = ""; for (int k = ip; in[k]; k++) strcat(rest, show(in[k]));
        char top = stack[sp-1], a = in[ip];
        if (top == '$' && a == '$') { printf("%-18s %-14s accept\n", st, rest); break; }
        if (!isNT(top)) {
            if (top == a) { printf("%-18s %-14s match %s\n", st, rest, show(a)); sp--; ip++; }
            else { printf("%-18s %-14s error: expected %s\n", st, rest, show(top)); ok = 0; break; }
        } else {
            if (!strchr(TERM, a) || !table[ntIndex(top)][tIndex(a)]) {
                printf("%-18s %-14s error: no rule for %s on %s\n", st, rest, show(top), show(a)); ok = 0; break;
            }
            int p = table[ntIndex(top)][tIndex(a)] - 1;
            char act[40] = "";
            if (rhs[p][0] == '#') strcpy(act, "eps");
            for (const char *s = rhs[p]; *s && *s != '#'; s++) { strcat(act, show(*s)); strcat(act, " "); }
            printf("%-18s %-14s %s -> %s\n", st, rest, show(top), act);
            sp--;
            if (rhs[p][0] != '#')
                for (int k = (int)strlen(rhs[p]) - 1; k >= 0; k--) stack[sp++] = rhs[p][k];
        }
    }
    printf("\n%s\n", ok ? "String Accepted." : "String Rejected.");
    return 0;
}

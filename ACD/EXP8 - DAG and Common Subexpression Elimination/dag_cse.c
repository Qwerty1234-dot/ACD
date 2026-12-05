/* Experiment 8: DAG construction and Common Sub-expression Elimination.
   Input : n three-address style statements such as  a=b+c   (op is one of + - * /)
   Output: DAG nodes, the common sub-expressions found, and optimized intermediate code.
   A node is identified by (operator, left child, right child). If the same triple is
   met again, the existing node is reused instead of creating a new one.            */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXN 100   /* max DAG nodes      */
#define MAXS 20    /* max statements     */

typedef struct { char op; int l, r; char name[20]; char text[50]; char labels[10][20]; int nl; } Node;
static Node node[MAXN]; static int nn = 0;

typedef struct { char var[20]; int node; } Bind;     /* variable -> node that holds its value */
static Bind bind[MAXN]; static int nb = 0;

static int lookupVar(const char *v)
{
    for (int i = nb - 1; i >= 0; i--) if (strcmp(bind[i].var, v) == 0) return bind[i].node;
    return -1;
}
static void setVar(const char *v, int nd)
{
    for (int i = 0; i < nb; i++) if (strcmp(bind[i].var, v) == 0) { bind[i].node = nd; return; }
    strcpy(bind[nb].var, v); bind[nb++].node = nd;
}
static int leaf(const char *v)                        /* node for an operand */
{
    int k = lookupVar(v);
    if (k >= 0) return k;
    node[nn].op = 0; node[nn].l = node[nn].r = -1; strcpy(node[nn].name, v);
    setVar(v, nn);
    return nn++;
}
static int findNode(char op, int l, int r)
{
    for (int i = 0; i < nn; i++)
        if (node[i].op == op && ((node[i].l == l && node[i].r == r) ||
            ((op == '+' || op == '*') && node[i].l == r && node[i].r == l)))   /* + and * are commutative */
            return i;
    return -1;
}

int main(void)
{
    int n;
    char in[MAXS][60], lhs[MAXS][20], a[MAXS][20], b[MAXS][20], op[MAXS];
    int target[MAXS], reused[MAXS], uses[MAXN] = {0}, tmp[MAXN];

    printf("Enter number of statements: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXS) { printf("Invalid count.\n"); return 1; }
    for (int i = 0; i < n; i++) {
        printf("Enter Expression %d (Example: a=b+c): ", i + 1);
        scanf("%59s", in[i]);
    }

    for (int i = 0; i < n; i++) {                       /* parse: lhs=a op b  */
        char *eq = strchr(in[i], '=');
        if (!eq) { printf("Bad statement: %s\n", in[i]); return 1; }
        int L = (int)(eq - in[i]); strncpy(lhs[i], in[i], L); lhs[i][L] = 0;
        char *rhs = eq + 1; char *p = rhs; op[i] = 0;
        while (*p && (isalnum((unsigned char)*p) || *p == '_')) p++;
        if (*p == '+' || *p == '-' || *p == '*' || *p == '/') {
            op[i] = *p; strncpy(a[i], rhs, p - rhs); a[i][p - rhs] = 0; strcpy(b[i], p + 1);
        } else { strcpy(a[i], rhs); b[i][0] = 0; }      /* simple copy: x=y */
    }

    printf("\nOriginal Code:\n");
    for (int i = 0; i < n; i++) printf("  %s\n", in[i]);

    /* Build the DAG */
    for (int i = 0; i < n; i++) {
        reused[i] = 0; target[i] = -1;
        if (!op[i]) { target[i] = leaf(a[i]); setVar(lhs[i], target[i]); continue; }
        int l = leaf(a[i]), r = leaf(b[i]);
        int k = findNode(op[i], l, r);
        if (k >= 0) reused[i] = 1;
        else { k = nn++; node[k].op = op[i]; node[k].l = l; node[k].r = r; node[k].name[0] = 0;
                 snprintf(node[k].text, sizeof node[k].text, "%s%c%s", a[i], op[i], b[i]); }
        uses[k]++; target[i] = k;
        strcpy(node[k].labels[node[k].nl++], lhs[i]);
        setVar(lhs[i], k);
    }

    printf("\nDAG nodes:\n");
    for (int i = 0; i < nn; i++) {
        if (node[i].op == 0) { printf("  N%d : leaf  %s\n", i + 1, node[i].name); continue; }
        printf("  N%d : (%c)  left=N%d  right=N%d   labels:", i + 1, node[i].op, node[i].l + 1, node[i].r + 1);
        for (int j = 0; j < node[i].nl; j++) printf(" %s", node[i].labels[j]);
        printf("\n");
    }

    int found = 0;
    for (int i = 0; i < nn; i++) if (node[i].op && uses[i] > 1) {
        if (!found) printf("\nCommon Sub-expression Found:\n");
        printf("  %s  (computed once in N%d, used %d times)\n", node[i].text, i + 1, uses[i]);
        found = 1;
    }
    if (!found) printf("\nNo Common Sub-expression Found.\n");

    /* Generate optimized code: nodes used more than once get a temporary */
    int t = 0;
    for (int i = 0; i < nn; i++) tmp[i] = (node[i].op && uses[i] > 1) ? ++t : 0;
    printf("\nOptimized Intermediate Code:\n");
    int done[MAXN] = {0};
    for (int i = 0; i < n; i++) {
        if (!op[i]) { printf("  %s = %s\n", lhs[i], a[i]); continue; }
        int k = target[i];
        if (tmp[k]) {
            if (!done[k]) { printf("  t%d = %s%c%s\n", tmp[k], a[i], op[i], b[i]); done[k] = 1; }
            printf("  %s = t%d\n", lhs[i], tmp[k]);
        } else printf("  %s = %s%c%s\n", lhs[i], a[i], op[i], b[i]);
    }
    return 0;
}

#include <stdio.h>
#include <string.h>

int main()
{
    int n, i, j, nodes = 0, t = 0;
    char stmt[10][30], lhs[10][10], rhs[10][20];
    int node[10], count[10] = {0}, temp[10] = {0};

    printf("Enter number of statements: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Enter Expression %d (Example: a=b+c): ", i + 1);
        scanf("%s", stmt[i]);
        char *eq = strchr(stmt[i], '=');
        strcpy(rhs[i], eq + 1);                       /* right side */
        strncpy(lhs[i], stmt[i], eq - stmt[i]);       /* left side  */
        lhs[i][eq - stmt[i]] = '\0';
    }

    /* Build DAG: a statement whose right side was already seen reuses the old node */
    for (i = 0; i < n; i++) {
        node[i] = -1;
        for (j = 0; j < i; j++)
            if (strcmp(rhs[i], rhs[j]) == 0) { node[i] = node[j]; break; }
        if (node[i] == -1) node[i] = nodes++;
        count[node[i]]++;
    }

    printf("\nDAG nodes:\n");
    for (j = 0; j < nodes; j++) {
        for (i = 0; node[i] != j; i++);               /* first statement of node j */
        printf("  N%d : %s   labels:", j + 1, rhs[i]);
        for (i = 0; i < n; i++) if (node[i] == j) printf(" %s", lhs[i]);
        printf("\n");
    }

    int found = 0;
    for (j = 0; j < nodes; j++)
        if (count[j] > 1) {
            for (i = 0; node[i] != j; i++);
            printf("\nCommon Sub-expression Found: %s\n", rhs[i]);
            found = 1;
        }
    if (!found) printf("\nNo Common Sub-expression Found.\n");

    printf("\nOptimized Intermediate Code:\n");
    for (i = 0; i < n; i++) {
        int k = node[i];
        if (count[k] > 1) {                           /* shared node: compute once into a temporary */
            if (temp[k] == 0) { temp[k] = ++t; printf("t%d = %s\n", t, rhs[i]); }
            printf("%s = t%d\n", lhs[i], temp[k]);
        } else
            printf("%s\n", stmt[i]);
    }
    return 0;
}

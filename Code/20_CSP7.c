#include <stdio.h>

char *vn[] = {"V1", "V2", "V3", "V4", "V5"};
int vc[5] = {50, 60, 80, 70, 40};              /* vehicle capacity            */
int vs[5] = { 8,  8, 12,  9, 14};              /* vehicle available from hour */
int ve[5] = {14, 18, 20, 17, 20};              /* vehicle available till hour */

int ld[10] = {20, 35, 15, 40, 25, 30, 10, 45, 20, 30};   /* package load          */
int ls[10] = { 8,  9, 10, 13, 14,  8, 15,  9, 12, 16};   /* delivery window start */
int le[10] = {12, 13, 16, 18, 19, 11, 20, 17, 18, 20};   /* delivery window end   */

int val[10], used[5], backs = 0;
char *why[] = {"OK", "time restriction violated", "capacity exceeded"};

/* 0 = location i can go on vehicle v, otherwise a reason code */
int chk(int i, int v)
{
    if (ls[i] < vs[v] || le[i] > ve[v]) return 1;
    if (used[v] + ld[i] > vc[v]) return 2;
    return 0;
}

int solve(int i)
{
    int v, r;
    if (i == 10) return 1;
    for (v = 0; v < 5; v++) {
        r = chk(i, v);
        printf("L%d -> %s : %s\n", i + 1, vn[v], why[r]);
        if (r) continue;
        val[i] = v;
        used[v] += ld[i];
        if (solve(i + 1)) return 1;
        used[v] -= ld[i];
        printf("BACKTRACK from L%d\n", i + 1);
        backs++;
    }
    return 0;
}

int main(void)
{
    int i, v;

    printf("DELIVERY ASSIGNMENT - CSP (BACKTRACKING)\n");
    printf("Variables: 10 locations   Domain: 5 vehicles\n");
    printf("Constraints: vehicle capacity, delivery time window\n\n");

    if (!solve(0)) {
        printf("\nNO VALID ASSIGNMENT EXISTS\n");
        return 1;
    }

    printf("\n==============================\n");
    printf("FINAL DELIVERY ASSIGNMENT\n");
    printf("==============================\n");
    for (i = 0; i < 10; i++)
        printf("L%-2d (load %2d, window %02d-%02d) -> %s\n",
               i + 1, ld[i], ls[i], le[i], vn[val[i]]);

    printf("\nVehicle load summary\n");
    for (v = 0; v < 5; v++) {
        printf("%s (%02d-%02d) %2d/%2d : ", vn[v], vs[v], ve[v], used[v], vc[v]);
        for (i = 0; i < 10; i++)
            if (val[i] == v) printf("L%d ", i + 1);
        printf("\n");
    }
    printf("\nAll constraints satisfied. Backtracks = %d\n", backs);
    return 0;
}
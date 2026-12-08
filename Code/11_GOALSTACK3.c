#include <stdio.h>

/* Facts (state predicates) */
char *fact[] = {"ARRIVED", "REGISTERED", "EXAMINED", "BED_ALLOCATED", "ADMITTED"};

/* Operators (activities): preconditions (-1 = none) and the fact each one adds */
char *opn[] = {"Registration", "Medical_Examination", "Bed_Allocation", "Admission_Confirmation"};
int pre[4][3] = { {0,-1,-1}, {1,-1,-1}, {2,-1,-1}, {1,2,3} };
int add[4]    = { 1, 2, 3, 4 };

int st[100], top = -1;      /* goal stack: <100 = goal fact, >=100 = operator */
int s[5];                   /* current state: 1 = true */

void show(void)
{
    int i;
    printf("  STACK (top first): ");
    if (top < 0) printf("EMPTY");
    for (i = top; i >= 0; i--) {
        if (st[i] < 100) printf("[%s] ", fact[st[i]]);
        else             printf("<%s> ", opn[st[i] - 100]);
    }
    printf("\n");
}

int main(void)
{
    int i, x, o, ok, step = 0, plan[20], n = 0;

    printf("HOSPITAL ADMISSION - GOAL STACK PLANNING\n\n");
    printf("Enter initial state (1=true, 0=false)\n");
    for (i = 0; i < 4; i++) {
        printf("  %s : ", fact[i]);
        scanf("%d", &s[i]);
    }
    s[4] = 0;
    printf("\nGOAL: %s\n\n", fact[4]);

    st[++top] = 4;                          /* push main goal */
    show();

    while (top >= 0) {
        x = st[top];
        printf("\nStep %d\n", ++step);

        if (x < 100) {                      /* goal on top */
            top--;
            printf("  POP goal %s -> ", fact[x]);
            if (s[x]) { printf("already satisfied\n"); show(); continue; }
            printf("not satisfied\n");
            for (o = 0; o < 4 && add[o] != x; o++) ;
            if (o == 4) {
                printf("  No activity can achieve %s. PLAN FAILED.\n", fact[x]);
                return 1;
            }
            printf("  PUSH operator %s and its preconditions\n", opn[o]);
            st[++top] = 100 + o;
            for (i = 2; i >= 0; i--)
                if (pre[o][i] >= 0) st[++top] = pre[o][i];
        } else {                            /* operator on top */
            o = x - 100;
            ok = 1;
            for (i = 0; i < 3; i++)
                if (pre[o][i] >= 0 && !s[pre[o][i]]) ok = 0;
            if (!ok) { printf("  Preconditions not met. PLAN FAILED.\n"); return 1; }
            top--;
            s[add[o]] = 1;
            plan[n++] = o;
            printf("  POP & EXECUTE %s -> %s becomes TRUE\n", opn[o], fact[add[o]]);
        }
        show();
    }

    printf("\n==============================\n");
    printf("FINAL PLAN (admission sequence)\n");
    printf("==============================\n");
    for (i = 0; i < n; i++) printf("%d. %s\n", i + 1, opn[plan[i]]);
    printf("\nGOAL ACHIEVED: Patient is %s\n", fact[4]);
    return 0;
}
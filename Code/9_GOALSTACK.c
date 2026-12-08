#include <stdio.h>

/* Facts (state predicates) */
char *fact[] = {"ROBOT_AT_STORAGE_A", "HOLDING_PACKAGE", "ROBOT_AT_LOADING_AREA", "PACKAGE_ON_VEHICLE"};

/* Operator i achieves fact i. Preconditions (-1 = none) */
char *opn[] = {"Move_To_Storage_A", "Pick_Package", "Move_To_Loading_Area", "Place_On_Vehicle"};
int pre[4][2] = { {-1,-1}, {0,-1}, {1,-1}, {1,2} };

int st[100], top = -1;      /* goal stack: <100 = goal fact, >=100 = operator */
int s[4];                   /* current state: 1 = true */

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
    int i, x, o, step = 0, plan[20], n = 0;

    printf("WAREHOUSE ROBOT - GOAL STACK PLANNING\n\n");
    printf("Enter initial state (1=true, 0=false)\n");
    for (i = 0; i < 3; i++) {
        printf("  %s : ", fact[i]);
        scanf("%d", &s[i]);
    }
    s[3] = 0;
    printf("\nGOAL: %s\n\n", fact[3]);

    st[++top] = 3;                          /* push main goal */
    show();

    while (top >= 0) {
        x = st[top];
        printf("\nStep %d\n", ++step);

        if (x < 100) {                      /* goal on top */
            top--;
            printf("  POP goal %s -> ", fact[x]);
            if (s[x]) { printf("already satisfied\n"); show(); continue; }
            printf("not satisfied\n");
            printf("  PUSH operator %s and its preconditions\n", opn[x]);
            st[++top] = 100 + x;
            for (i = 1; i >= 0; i--)
                if (pre[x][i] >= 0) st[++top] = pre[x][i];
        } else {                            /* operator on top */
            o = x - 100;
            top--;
            s[o] = 1;
            plan[n++] = o;
            printf("  POP & EXECUTE %s -> %s becomes TRUE\n", opn[o], fact[o]);
        }
        show();
    }

    printf("\n==============================\n");
    printf("FINAL PLAN (robot actions)\n");
    printf("==============================\n");
    for (i = 0; i < n; i++) printf("%d. %s\n", i + 1, opn[plan[i]]);
    printf("\nGOAL ACHIEVED: Package is on the delivery vehicle\n");
    return 0;
}
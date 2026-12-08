#include <stdio.h>

/* Facts (state predicates) */
char *fact[] = {"POWER_ON", "LIGHTS_ON", "AC_ON", "DOOR_UNLOCKED", "CURTAINS_OPEN"};

/* Operator i achieves fact i. Preconditions (-1 = none) */
char *opn[] = {"Switch_On_Power", "Switch_On_Lights", "Switch_On_AC",
               "Unlock_Main_Door", "Open_Curtains"};
int pre[5] = { -1, 0, 0, -1, 0 };      /* lights, AC and curtains need power */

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
    int i, x, o, step = 0, plan[20], n = 0;

    printf("SMART HOME ASSISTANT - GOAL STACK PLANNING\n\n");
    printf("Enter initial state (1=true, 0=false)\n");
    for (i = 0; i < 5; i++) {
        printf("  %s : ", fact[i]);
        scanf("%d", &s[i]);
    }

    printf("\nGOAL: LIGHTS_ON ^ AC_ON ^ DOOR_UNLOCKED ^ CURTAINS_OPEN\n\n");

    /* push combined goal as 4 sub-goals (first goal ends on top) */
    for (i = 4; i >= 1; i--) st[++top] = i;
    show();

    while (top >= 0) {
        x = st[top];
        printf("\nStep %d\n", ++step);

        if (x < 100) {                      /* goal on top */
            top--;
            printf("  POP goal %s -> ", fact[x]);
            if (s[x]) { printf("already satisfied\n"); show(); continue; }
            printf("not satisfied\n");
            printf("  PUSH operator %s", opn[x]);
            st[++top] = 100 + x;
            if (pre[x] >= 0) {
                printf(" and precondition %s", fact[pre[x]]);
                st[++top] = pre[x];
            }
            printf("\n");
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
    printf("FINAL PLAN (house preparation)\n");
    printf("==============================\n");
    for (i = 0; i < n; i++) printf("%d. %s\n", i + 1, opn[plan[i]]);
    printf("\nGOAL ACHIEVED: House is ready for the resident\n");
    return 0;
}
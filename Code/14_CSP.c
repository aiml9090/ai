#include <stdio.h>

#define N 5
#define SLOTS 12

char *sub[]={"AI","CN","DBMS","OS","ML"};

int conflict[N][N];
int slot[N];

/* Check whether assignment is valid */
int safe(int x,int t)
{
    int i;

    for(i=0;i<x;i++)
        if(conflict[x][i] && slot[i]==t)
            return 0;

    return 1;
}

/* Backtracking algorithm */
int solve(int x)
{
    int t;

    if(x==N)
        return 1;

    for(t=0;t<SLOTS;t++)
    {
        if(safe(x,t))
        {
            slot[x]=t;

            if(solve(x+1))
                return 1;

            slot[x]=-1;
        }
    }

    return 0;
}

int main(void)
{
    int i,j;

    printf("EXAM TIMETABLE USING CSP\n");

    printf("Enter 5x5 conflict matrix:\n");

    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            scanf("%d",&conflict[i][j]);

    for(i=0;i<N;i++)
        slot[i]=-1;

    if(solve(0))
    {
        printf("\nFINAL EXAM TIMETABLE\n");
        printf("Subject\tDay\tSlot\n");

        for(i=0;i<N;i++)
            printf("%s\t%d\t%d\n",
                   sub[i],slot[i]/4+1,
                   slot[i]%4+1);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("No valid timetable found!");

    return 0;
}
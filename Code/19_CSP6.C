#include <stdio.h>

#define N 6
#define T 12

char *op[]={"J1-O1","J1-O2","J2-O1",
            "J2-O2","J3-O1","J3-O2"};

int machine[N],duration[N],start[N];

/* Previous operation (-1 means none) */
int pre[N]={-1,0,-1,2,-1,4};

/* Check constraints */
int safe(int x,int t)
{
    int i;

    /* Time limit constraint */
    if(t+duration[x]>T)
        return 0;

    /* Precedence constraint */
    if(pre[x]!=-1)
        if(t<start[pre[x]]+duration[pre[x]])
            return 0;

    /* Machine overlapping constraint */
    for(i=0;i<x;i++)
    {
        if(machine[x]==machine[i])
            if(t<start[i]+duration[i] &&
               start[i]<t+duration[x])
                return 0;
    }

    return 1;
}

/* Backtracking algorithm */
int solve(int x)
{
    int t;

    if(x==N)
        return 1;

    for(t=0;t<T;t++)
    {
        if(safe(x,t))
        {
            start[x]=t;

            if(solve(x+1))
                return 1;

            start[x]=-1;
        }
    }

    return 0;
}

int main(void)
{
    int i;

    printf("JOB SCHEDULING USING CSP\n");

    printf("Enter machine and duration:\n");

    for(i=0;i<N;i++)
    {
        printf("%s: ",op[i]);
        scanf("%d%d",&machine[i],&duration[i]);
        start[i]=-1;
    }

    if(solve(0))
    {
        printf("\nFINAL JOB SCHEDULE\n");
        printf("Operation Machine Start End\n");

        for(i=0;i<N;i++)
            printf("%s\t  M%d\t  %d\t%d\n",
                   op[i],machine[i],start[i],
                   start[i]+duration[i]);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("\nNo valid schedule possible!");

    return 0;
}
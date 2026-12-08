#include <stdio.h>

#define N 5
#define M 3

char *shift[]={"Morning","Afternoon","Night"};

int avail[N][M];
int minimum[M],count[M]={0};
int assign[N];

/* Check availability constraint */
int safe(int e,int s)
{
    return avail[e][s]==1;
}

/* Backtracking algorithm */
int solve(int e)
{
    int s,i;

    if(e==N)
    {
        for(i=0;i<M;i++)
            if(count[i]<minimum[i])
                return 0;

        return 1;
    }

    for(s=0;s<M;s++)
    {
        if(safe(e,s))
        {
            assign[e]=s;
            count[s]++;

            if(solve(e+1))
                return 1;

            assign[e]=-1;
            count[s]--;
        }
    }

    return 0;
}

int main(void)
{
    int i,j;

    printf("EMPLOYEE SCHEDULING USING CSP\n");

    printf("Enter 5x3 availability matrix:\n");

    for(i=0;i<N;i++)
        for(j=0;j<M;j++)
            scanf("%d",&avail[i][j]);

    printf("Enter minimum employees for each shift:\n");

    for(i=0;i<M;i++)
        scanf("%d",&minimum[i]);

    for(i=0;i<N;i++)
        assign[i]=-1;

    if(solve(0))
    {
        printf("\nFINAL SHIFT SCHEDULE\n");

        for(i=0;i<N;i++)
            printf("Employee %d: %s\n",
                   i+1,shift[assign[i]]);

        printf("\nSHIFT STAFFING:\n");

        for(i=0;i<M;i++)
            printf("%s: %d employees\n",
                   shift[i],count[i]);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("\nNo valid shift schedule possible!");

    return 0;
}
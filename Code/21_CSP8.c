#include <stdio.h>

#define N 3
#define M 6
#define K 3

int skill[M][K],req[N][K];
int used[M]={0};
int assign[N][2];

/* Check constraints */
int safe(int p,int a,int b)
{
    int i;

    /* Student already assigned */
    if(used[a] || used[b])
        return 0;

    /* Required skills constraint */
    for(i=0;i<K;i++)
        if(req[p][i] &&
           !skill[a][i] && !skill[b][i])
            return 0;

    return 1;
}

/* Backtracking algorithm */
int solve(int p)
{
    int a,b;

    if(p==N)
        return 1;

    for(a=0;a<M;a++)
    {
        for(b=a+1;b<M;b++)
        {
            if(safe(p,a,b))
            {
                assign[p][0]=a;
                assign[p][1]=b;

                used[a]=used[b]=1;

                if(solve(p+1))
                    return 1;

                used[a]=used[b]=0;

                assign[p][0]=-1;
                assign[p][1]=-1;
            }
        }
    }

    return 0;
}

int main(void)
{
    int i,j;

    printf("PROJECT ALLOCATION USING CSP\n");

    printf("Enter student skill matrix (6x3):\n");

    for(i=0;i<M;i++)
        for(j=0;j<K;j++)
            scanf("%d",&skill[i][j]);

    printf("Enter project requirement matrix (3x3):\n");

    for(i=0;i<N;i++)
        for(j=0;j<K;j++)
            scanf("%d",&req[i][j]);

    if(solve(0))
    {
        printf("\nFINAL PROJECT ALLOCATION\n");

        for(i=0;i<N;i++)
            printf("Project %d: Student %d, Student %d\n",
                   i+1,assign[i][0]+1,
                   assign[i][1]+1);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("\nNo valid allocation possible!");

    return 0;
}
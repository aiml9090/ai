#include <stdio.h>

#define N 3
#define M 4

char *crew[]={"P1","P2","C1","C2"};

int comb[4][2]={{0,2},{0,3},{1,2},{1,3}};

int qual[N][M],avail[N][M];
int start[N],end[N];
int limit[M],hours[M]={0};
int assign[N];

/* Check constraints */
int safe(int f,int c)
{
    int i,j,k,p,d;

    d=end[f]-start[f];

    for(j=0;j<2;j++)
    {
        p=comb[c][j];

        /* Qualification and availability */
        if(!qual[f][p] || !avail[f][p])
            return 0;

        /* Duty hours */
        if(hours[p]+d>limit[p])
            return 0;

        /* Overlapping flights */
        for(i=0;i<f;i++)
            if(start[f]<end[i] && start[i]<end[f])
                for(k=0;k<2;k++)
                    if(comb[assign[i]][k]==p)
                        return 0;
    }

    return 1;
}

/* Backtracking */
int solve(int f)
{
    int c,p,q,d;

    if(f==N)
        return 1;

    d=end[f]-start[f];

    for(c=0;c<4;c++)
    {
        if(safe(f,c))
        {
            p=comb[c][0];
            q=comb[c][1];

            assign[f]=c;
            hours[p]+=d;
            hours[q]+=d;

            if(solve(f+1))
                return 1;

            assign[f]=-1;
            hours[p]-=d;
            hours[q]-=d;
        }
    }

    return 0;
}

int main(void)
{
    int i,j,c;

    printf("Enter flight start and end times:\n");
    for(i=0;i<N;i++)
        scanf("%d%d",&start[i],&end[i]);

    printf("Enter qualification matrix:\n");
    for(i=0;i<N;i++)
        for(j=0;j<M;j++)
            scanf("%d",&qual[i][j]);

    printf("Enter availability matrix:\n");
    for(i=0;i<N;i++)
        for(j=0;j<M;j++)
            scanf("%d",&avail[i][j]);

    printf("Enter maximum duty hours:\n");
    for(i=0;i<M;i++)
        scanf("%d",&limit[i]);

    for(i=0;i<N;i++)
        assign[i]=-1;

    if(solve(0))
    {
        printf("\nFINAL CREW ASSIGNMENT\n");

        for(i=0;i<N;i++)
        {
            c=assign[i];

            printf("Flight %d: %s %s\n",i+1,
                   crew[comb[c][0]],
                   crew[comb[c][1]]);
        }

        printf("\nTOTAL DUTY HOURS:\n");

        for(i=0;i<M;i++)
            printf("%s: %d hours\n",crew[i],hours[i]);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("No valid assignment possible!");

    return 0;
}
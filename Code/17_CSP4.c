#include <stdio.h>

#define N 7
#define M 4

char *name[]={"A","B","C","D","E","F","G"};
char *col[]={"Red","Green","Blue","Yellow"};

int adj[N][N],color[N];

/* Check coloring constraint */
int safe(int x,int c)
{
    int i;

    for(i=0;i<N;i++)
        if(adj[x][i] && color[i]==c)
            return 0;

    return 1;
}

/* Backtracking algorithm */
int solve(int x)
{
    int c;

    if(x==N)
        return 1;

    for(c=0;c<M;c++)
    {
        if(safe(x,c))
        {
            color[x]=c;

            if(solve(x+1))
                return 1;

            color[x]=-1;
        }
    }

    return 0;
}

int main(void)
{
    int i,j;

    printf("MAP COLORING USING CSP\n");

    printf("Enter 7x7 adjacency matrix:\n");

    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            scanf("%d",&adj[i][j]);

    for(i=0;i<N;i++)
        color[i]=-1;

    if(solve(0))
    {
        printf("\nFINAL MAP COLORING:\n");

        for(i=0;i<N;i++)
            printf("State %s: %s\n",
                   name[i],col[color[i]]);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("\nNo valid coloring possible!");

    return 0;
}
#include <stdio.h>
#define N 20

int a[N][N],vis[N],p[N],n,s,g;

void reset()
{
    int i;
    for(i=0;i<n;i++)
    {
        vis[i]=0;
        p[i]=-1;
    }
}

void bfs()
{
    int q[N],f=0,r=0,u,i;
    q[r++]=s;
    vis[s]=1;

    while(f<r)
    {
        u=q[f++];
        printf("%d ",u);

        for(i=0;i<n;i++)
            if(a[u][i] && !vis[i])
            {
                q[r++]=i;
                vis[i]=1;
                p[i]=u;
            }
    }
}

void dfs(int u)
{
    int i;
    vis[u]=1;
    printf("%d ",u);

    for(i=0;i<n;i++)
        if(a[u][i] && !vis[i])
        {
            p[i]=u;
            dfs(i);
        }
}

void result()
{
    int i,k=0,b[N],flag=0;

    if(vis[g])
    {
        printf("\nPath exists");
        printf("\nPath: ");
        for(i=g;i!=-1;i=p[i])
            b[k++]=i;

        for(i=k-1;i>=0;i--)
            printf("%d ",b[i]);
    }
    else
        printf("\nNo path exists");

    printf("\nUnreachable junctions: ");
    for(i=0;i<n;i++)
        if(!vis[i])
        {
            printf("%d ",i);
            flag=1;
        }

    if(!flag) printf("None");
    printf("\n");
}

int main()
{
    int i,j;

    printf("Enter number of junctions: ");
    scanf("%d",&n);

    printf("Enter adjacency matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<n;j++)
            scanf("%d",&a[i][j]);

    printf("Enter reservoir and target: ");
    scanf("%d%d",&s,&g);

    reset();
    printf("\nBFS Visited: ");
    bfs();
    result();

    reset();
    printf("\nDFS Visited: ");
    dfs(s);
    result();

    return 0;
}
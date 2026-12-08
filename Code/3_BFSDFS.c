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

int path()
{
    int i,k=0,b[N];
    if(!vis[g])
    {
        printf("\nNo path found\n");
        return -1;
    }
    for(i=g;i!=-1;i=p[i])
        b[k++]=i;

    printf("\nPath: ");
    for(i=k-1;i>=0;i--)
        printf("%d ",b[i]);

    printf("\nEdges: %d\n",k-1);
    return k-1;
}

int bfs()
{
    int q[N],f=0,r=0,u,i;
    reset();
    q[r++]=s;
    vis[s]=1;

    printf("\nBFS Traversal: ");
    while(f<r)
    {
        u=q[f++];
        printf("%d ",u);
        if(u==g) break;

        for(i=0;i<n;i++)
            if(a[u][i] && !vis[i])
            {
                q[r++]=i;
                vis[i]=1;
                p[i]=u;
            }
    }
    return path();
}

int dfs(int u)
{
    int i;
    vis[u]=1;
    printf("%d ",u);

    if(u==g) return 1;

    for(i=0;i<n;i++)
        if(a[u][i] && !vis[i])
        {
            p[i]=u;
            if(dfs(i)) return 1;
        }
    return 0;
}

int main()
{
    int i,j,b,d;

    printf("Enter number of buildings: ");
    scanf("%d",&n);

    printf("Enter adjacency matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<n;j++)
            scanf("%d",&a[i][j]);

    printf("Enter source and destination: ");
    scanf("%d%d",&s,&g);

    b=bfs();

    reset();
    printf("\nDFS Traversal: ");
    dfs(s);
    d=path();

    if(b==-1)
        printf("\nEvacuation not possible");
    else if(b==d)
        printf("\nBoth paths have equal length");
    else
        printf("\nBFS gives shortest path");

    return 0;
}
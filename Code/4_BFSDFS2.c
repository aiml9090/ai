#include <stdio.h>
#define N 20

int a[N][N],visited[N],parent[N],n,count;

void route(int s,int g)
{
    int p[N],k=0,i;

    while(g!=-1)
    {
        p[k++]=g;
        g=parent[g];
    }

    printf("Route: ");

    for(i=k-1;i>=0;i--)
        printf("%d ",p[i]);
}

void bfs(int s,int g)
{
    int q[N],front=0,rear=0,i,u;

    for(i=0;i<n;i++)
    {
        visited[i]=0;
        parent[i]=-1;
    }

    visited[s]=1;
    q[rear++]=s;
    count=0;

    printf("\nBFS Visited: ");

    while(front<rear)
    {
        u=q[front++];
        printf("%d ",u);
        count++;

        if(u==g)
            break;

        for(i=0;i<n;i++)
        {
            if(a[u][i] && !visited[i])
            {
                visited[i]=1;
                parent[i]=u;
                q[rear++]=i;
            }
        }
    }

    printf("\nNodes Explored: %d\n",count);

    if(visited[g])
        route(s,g);
    else
        printf("No route found");
}

void dfs(int u,int g)
{
    int i;

    if(visited[u])
        return;

    visited[u]=1;

    printf("%d ",u);
    count++;

    if(u==g)
        return;

    for(i=0;i<n;i++)
    {
        if(a[u][i] && !visited[i])
        {
            parent[i]=u;
            dfs(i,g);

            if(visited[g])
                return;
        }
    }
}

int main()
{
    int i,j,s,g;

    printf("Enter number of locations: ");
    scanf("%d",&n);

    printf("Enter adjacency matrix:\n");

    for(i=0;i<n;i++)
        for(j=0;j<n;j++)
            scanf("%d",&a[i][j]);

    printf("Enter pharmacy and patient room nodes: ");
    scanf("%d%d",&s,&g);

    bfs(s,g);

    for(i=0;i<n;i++)
    {
        visited[i]=0;
        parent[i]=-1;
    }

    count=0;

    printf("\n\nDFS Visited: ");
    dfs(s,g);

    printf("\nNodes Explored: %d\n",count);

    if(visited[g])
        route(s,g);
    else
        printf("No route found");

    return 0;
}
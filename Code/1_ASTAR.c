#include <stdio.h>
#include <math.h>

#define N 20
#define INF 999999

int main()
{
    int a[N][N], open[N]={0}, closed[N]={0}, p[N];
    int n,s,t,i,j,u,k=1,path[N],c=0;
    float x[N],y[N],g[N],h[N],min;

    printf("Enter number of nodes: ");
    scanf("%d",&n);

    printf("Enter coordinates of each node:\n");
    for(i=0;i<n;i++)
        scanf("%f%f",&x[i],&y[i]);

    printf("Enter adjacency matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<n;j++)
            scanf("%d",&a[i][j]);

    printf("Enter start and goal node: ");
    scanf("%d%d",&s,&t);

    for(i=0;i<n;i++)
    {
        g[i]=INF;
        p[i]=-1;
        h[i]=sqrt(pow(x[i]-x[t],2)+pow(y[i]-y[t],2));
    }

    g[s]=0;
    open[s]=1;

    while(1)
    {
        u=-1;
        min=INF;

        for(i=0;i<n;i++)
            if(open[i] && g[i]+h[i]<min)
            {
                min=g[i]+h[i];
                u=i;
            }

        if(u==-1) break;

        open[u]=0;
        closed[u]=1;

        if(u!=t)
            for(i=0;i<n;i++)
                if(a[u][i]>0 && g[u]+a[u][i]<g[i])
                {
                    g[i]=g[u]+a[u][i];
                    p[i]=u;
                    open[i]=1;
                    closed[i]=0;
                }

        printf("\nIteration %d",k++);
        printf("\nOPEN: ");
        for(i=0;i<n;i++)
            if(open[i]) printf("%d ",i);

        printf("\nCLOSED: ");
        for(i=0;i<n;i++)
            if(closed[i]) printf("%d ",i);

        if(u==t)
        {
            printf("\n\nShortest Path: ");
            for(i=t;i!=-1;i=p[i])
                path[c++]=i;

            for(i=c-1;i>=0;i--)
                printf("%d ",path[i]);

            printf("\nTotal Time: %.2f minutes",g[t]);
            return 0;
        }
    }

    printf("\nNo path found");
    return 0;
}
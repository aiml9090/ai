#include <stdio.h>
#define N 20

int main()
{
    int a[N][N],h[N],o[N]={0},c[N]={0},p[N],b[N];
    int n,s,t,i,j,u,k=1,m=0,min;
    long cost=0;

    printf("Enter number of locations: ");
    scanf("%d",&n);

    printf("Enter adjacency matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<n;j++)
            scanf("%d",&a[i][j]);

    printf("Enter heuristic values:\n");
    for(i=0;i<n;i++)
    {
        scanf("%d",&h[i]);
        p[i]=-1;
    }

    printf("Enter hotel and destination: ");
    scanf("%d%d",&s,&t);

    o[s]=1;

    while(1)
    {
        u=-1;
        min=32767;

        for(i=0;i<n;i++)
            if(o[i] && h[i]<min)
            {
                min=h[i];
                u=i;
            }

        if(u==-1) break;

        o[u]=0;
        c[u]=1;

        if(u!=t)
            for(i=0;i<n;i++)
                if(a[u][i]>0 && !o[i] && !c[i])
                {
                    o[i]=1;
                    p[i]=u;
                }

        printf("\nIteration %d\nOPEN: ",k++);
        for(i=0;i<n;i++)
            if(o[i]) printf("%d ",i);

        printf("\nCLOSED: ");
        for(i=0;i<n;i++)
            if(c[i]) printf("%d ",i);

        if(u==t)
        {
            printf("\n\nRecommended Route: ");
            for(i=t;i!=-1;i=p[i])
            {
                b[m++]=i;
                if(p[i]!=-1) cost+=a[p[i]][i];
            }

            for(i=m-1;i>=0;i--)
                printf("%d ",b[i]);

            printf("\nTotal Distance: %ld km",cost);
            return 0;
        }
    }

    printf("\nNo route found");
    return 0;
}
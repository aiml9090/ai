#include <stdio.h>
#include <stdlib.h>

#define N 10
#define P 20
#define G 100

int c[N][N],d[N][N];
int src,dest;

int path[N],visited[N],len;

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Generate valid path using router priorities */
int route(int u,double a[])
{
    int j,b;

    visited[u]=1;
    path[len++]=u;

    if(u==dest)
        return 1;

    while(1)
    {
        b=-1;

        /* Select connected router with highest priority */
        for(j=0;j<N;j++)
        {
            if(c[u][j]>0 && !visited[j])
            {
                if(b==-1 || a[j]>a[b])
                    b=j;
            }
        }

        if(b==-1)
            break;

        if(route(b,a))
            return 1;
    }

    /* Backtrack */
    len--;

    return 0;
}

/* Calculate routing cost and delay */
double cost(double a[],int show)
{
    int j;
    long tc=0,td=0;

    len=0;

    for(j=0;j<N;j++)
        visited[j]=0;

    if(!route(src,a))
        return 1e9;

    for(j=0;j<len-1;j++)
    {
        tc+=c[path[j]][path[j+1]];
        td+=d[path[j]][path[j+1]];
    }

    if(show)
    {
        printf("\nPath: ");

        for(j=0;j<len;j++)
        {
            printf("%d",path[j]);

            if(j<len-1)
                printf(" -> ");
        }

        printf("\nTransmission cost: %ld",tc);
        printf("\nTransmission delay: %ld",td);
    }

    return (double)tc+td;
}

int main(void)
{
    int i,j,k,e,a,b,co,de;
    double f,r1,r2;

    srand(1);

    printf("Enter number of links: ");
    scanf("%d",&e);

    printf("Enter router1, router2, cost and delay:\n");

    for(i=0;i<e;i++)
    {
        scanf("%d%d%d%d",&a,&b,&co,&de);

        c[a][b]=c[b][a]=co;
        d[a][b]=d[b][a]=de;
    }

    printf("Enter source and destination: ");
    scanf("%d%d",&src,&dest);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=rnd();
            v[i][j]=rnd()*2-1;
        }

        pf[i]=1e30;
    }

    printf("\nIteration Fitness\n");

    for(k=0;k<=G;k++)
    {
        /* Evaluate particles */
        for(i=0;i<P;i++)
        {
            f=cost(x[i],0);

            /* Update personal best */
            if(f<pf[i])
            {
                pf[i]=f;

                for(j=0;j<N;j++)
                    pb[i][j]=x[i][j];
            }

            /* Update global best */
            if(f<gf)
            {
                gf=f;

                for(j=0;j<N;j++)
                    gb[j]=x[i][j];
            }
        }

        if(k%10==0)
            printf("%d\t%.2f\n",k,gf);

        if(k==G)
            break;

        /* Update velocity and position */
        for(i=0;i<P;i++)
        {
            for(j=0;j<N;j++)
            {
                r1=rnd();
                r2=rnd();

                v[i][j]=0.7*v[i][j]
                +1.5*r1*(pb[i][j]-x[i][j])
                +1.5*r2*(gb[j]-x[i][j]);

                x[i][j]+=v[i][j];

                /* Priority constraints */
                if(x[i][j]<0)
                    x[i][j]=0;

                if(x[i][j]>1)
                    x[i][j]=1;
            }
        }
    }

    if(gf>=1e9)
        printf("\nNo valid path exists!");
    else
    {
        printf("\nOPTIMIZED NETWORK PATH");

        cost(gb,1);

        printf("\nMinimum routing fitness: %.2f",gf);
    }

    return 0;
}
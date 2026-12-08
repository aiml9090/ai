#include <stdio.h>
#include <stdlib.h>

#define N 10
#define A 20
#define G 100

int c[N][N],d[N][N];
int path[A][N],best[N];
int len[A],blen;

int src,dest;

long length[A],bd=2147483647L;

double ph[N][N];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Select next router */
int selectnode(int u,int visited[])
{
    int j,b=-1;
    double w[N]={0},sum=0,r,z;

    for(j=0;j<N;j++)
    {
        if(!visited[j] && c[u][j]>0)
        {
            z=(double)c[u][j]+d[u][j];

            w[j]=ph[u][j]/(z*z);

            sum+=w[j];
            b=j;
        }
    }

    if(b==-1)
        return -1;

    /* Roulette wheel selection */
    r=rnd()*sum;

    for(j=0;j<N;j++)
    {
        if(!visited[j] && c[u][j]>0)
        {
            r-=w[j];

            if(r<0)
                return j;
        }
    }

    return b;
}

int main(void)
{
    int i,j,k,a,u,b,e,co,de;
    int visited[N];

    long tc=0,td=0;
    double q;

    srand(1);

    printf("Enter number of links: ");
    scanf("%d",&e);

    printf("Enter router1, router2, cost and delay:\n");

    /* Input network and initialize pheromone */
    for(i=0;i<e;i++)
    {
        scanf("%d%d%d%d",&u,&b,&co,&de);

        c[u][b]=c[b][u]=co;
        d[u][b]=d[b][u]=de;

        ph[u][b]=ph[b][u]=1.0;
    }

    printf("Enter source and destination: ");
    scanf("%d%d",&src,&dest);

    if(src<0 || src>=N || dest<0 ||
       dest>=N || src==dest)
    {
        printf("Invalid source or destination!");
        return 0;
    }

    printf("\nIteration Best Cost\n");

    for(k=1;k<=G;k++)
    {
        /* Construct paths for all ants */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                visited[j]=0;

            u=src;
            visited[u]=1;

            path[a][0]=u;
            len[a]=1;
            length[a]=0;

            /* Continue until destination */
            while(u!=dest)
            {
                b=selectnode(u,visited);

                if(b==-1)
                    break;

                path[a][len[a]++]=b;
                visited[b]=1;

                length[a]+=(long)c[u][b]+d[u][b];

                u=b;
            }

            /* Discard unsuccessful paths */
            if(u!=dest)
            {
                len[a]=0;
                continue;
            }

            /* Update best route */
            if(length[a]<bd)
            {
                bd=length[a];
                blen=len[a];

                for(i=0;i<blen;i++)
                    best[i]=path[a][i];
            }
        }

        /* Pheromone evaporation */
        for(i=0;i<N;i++)
        {
            for(j=0;j<N;j++)
                ph[i][j]*=0.5;
        }

        /* Pheromone deposition */
        for(a=0;a<A;a++)
        {
            if(len[a]==0)
                continue;

            q=100.0/length[a];

            for(i=0;i<len[a]-1;i++)
            {
                u=path[a][i];
                b=path[a][i+1];

                ph[u][b]+=q;
                ph[b][u]+=q;
            }
        }

        if(k==1 || k%10==0)
        {
            if(blen>0)
                printf("%d\t%ld\n",k,bd);
            else
                printf("%d\tNo route found\n",k);
        }
    }

    if(blen==0)
    {
        printf("\nNo valid route found!");
        return 0;
    }

    printf("\nOPTIMIZED NETWORK PATH\n");

    for(i=0;i<blen;i++)
    {
        printf("%d",best[i]);

        if(i<blen-1)
            printf(" -> ");
    }

    /* Calculate total cost and delay */
    for(i=0;i<blen-1;i++)
    {
        u=best[i];
        b=best[i+1];

        tc+=c[u][b];
        td+=d[u][b];
    }

    printf("\nTransmission cost: %ld",tc);
    printf("\nTransmission delay: %ld",td);
    printf("\nMinimum routing cost found: %ld",bd);

    return 0;
}
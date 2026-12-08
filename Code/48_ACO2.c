#include <stdio.h>
#include <stdlib.h>

#define N 5
#define A 20
#define G 100

int d[N][N];
int path[A][N],best[N];
int len[A],blen;

int src,dest;

long time[A],bt=2147483647L;

double ph[N][N];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Select next intersection */
int selectnode(int u,int visited[])
{
    int j,b=-1;
    double w[N]={0},sum=0,r;

    for(j=0;j<N;j++)
    {
        if(!visited[j] && d[u][j]>0)
        {
            w[j]=ph[u][j]/
                 ((double)d[u][j]*d[u][j]);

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
        if(!visited[j] && d[u][j]>0)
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
    int i,j,k,a,u,b,visited[N];
    double q;

    srand(1);

    printf("Enter travelling time matrix:\n");

    /* Input graph and initialize pheromone */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            scanf("%d",&d[i][j]);

            if(d[i][j]>0)
                ph[i][j]=1.0;
        }
    }

    printf("Enter hospital and emergency node:\n");
    scanf("%d%d",&src,&dest);

    if(src<0 || src>=N || dest<0 ||
       dest>=N || src==dest)
    {
        printf("Invalid source or destination!");
        return 0;
    }

    printf("\nIteration Best Time\n");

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
            time[a]=0;

            /* Continue until destination */
            while(u!=dest)
            {
                b=selectnode(u,visited);

                if(b==-1)
                    break;

                path[a][len[a]++]=b;
                visited[b]=1;

                time[a]+=d[u][b];
                u=b;
            }

            /* Discard unsuccessful paths */
            if(u!=dest)
            {
                len[a]=0;
                continue;
            }

            /* Update best route */
            if(time[a]<bt)
            {
                bt=time[a];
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

            q=100.0/time[a];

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
                printf("%d\t%ld\n",k,bt);
            else
                printf("%d\tNo route found\n",k);
        }
    }

    if(blen==0)
    {
        printf("\nNo valid route found!");
        return 0;
    }

    printf("\nOPTIMIZED AMBULANCE ROUTE\n");

    for(i=0;i<blen;i++)
    {
        printf("%d",best[i]);

        if(i<blen-1)
            printf(" -> ");
    }

    printf("\nMinimum travelling time found: %ld minutes",
           bt);

    return 0;
}
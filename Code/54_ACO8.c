#include <stdio.h>
#include <stdlib.h>

#define N 6
#define A 20
#define G 100

int d[N][N];
int tree[A][N-1][2],best[N-1][2];

long length[A],bd=2147483647L;

double ph[N][N];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Select next pipeline */
int selectedge(int visited[],int *u,int *v)
{
    int i,j;
    double sum=0,r,w;

    /* Calculate total transition weight */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(visited[i] && !visited[j] &&
               d[i][j]>0)
            {
                w=ph[i][j]/
                  ((double)d[i][j]*d[i][j]);

                sum+=w;
                *u=i;
                *v=j;
            }
        }
    }

    if(sum==0)
        return 0;

    /* Roulette wheel selection */
    r=rnd()*sum;

    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(visited[i] && !visited[j] &&
               d[i][j]>0)
            {
                w=ph[i][j]/
                  ((double)d[i][j]*d[i][j]);

                r-=w;

                if(r<0)
                {
                    *u=i;
                    *v=j;
                    return 1;
                }
            }
        }
    }

    return 1;
}

int main(void)
{
    int i,j,k,a,u,v,visited[N];
    double q;

    srand(1);

    printf("Enter 6 x 6 installation cost matrix:\n");

    /* Input costs and initialize pheromone */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            scanf("%d",&d[i][j]);

            if(d[i][j]>0)
                ph[i][j]=1.0;
        }
    }

    printf("\nIteration Best Cost\n");

    for(k=1;k<=G;k++)
    {
        /* Construct network for each ant */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                visited[j]=0;

            /* Start from central reservoir */
            visited[0]=1;
            length[a]=0;

            /* Select N-1 pipelines */
            for(i=0;i<N-1;i++)
            {
                if(!selectedge(visited,&u,&v))
                    break;

                tree[a][i][0]=u;
                tree[a][i][1]=v;

                visited[v]=1;

                length[a]+=d[u][v];
            }

            /* Discard incomplete networks */
            if(i<N-1)
            {
                length[a]=0;
                continue;
            }

            /* Update best network */
            if(length[a]<bd)
            {
                bd=length[a];

                for(i=0;i<N-1;i++)
                {
                    best[i][0]=tree[a][i][0];
                    best[i][1]=tree[a][i][1];
                }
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
            if(length[a]==0)
                continue;

            q=100.0/length[a];

            for(i=0;i<N-1;i++)
            {
                u=tree[a][i][0];
                v=tree[a][i][1];

                ph[u][v]+=q;
                ph[v][u]+=q;
            }
        }

        if(k==1 || k%10==0)
        {
            if(bd==2147483647L)
                printf("%d\tNo network\n",k);
            else
                printf("%d\t%ld\n",k,bd);
        }
    }

    if(bd==2147483647L)
    {
        printf("\nNo connected network found!");
        return 0;
    }

    printf("\nOPTIMIZED PIPELINE NETWORK\n");
    printf("From\tTo\tCost\n");

    for(i=0;i<N-1;i++)
    {
        u=best[i][0];
        v=best[i][1];

        printf("%d\t%d\t%d\n",u,v,d[u][v]);
    }

    printf("\nMinimum installation cost found: %ld",bd);

    return 0;
}
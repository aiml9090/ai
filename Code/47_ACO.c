#include <stdio.h>
#include <stdlib.h>

#define N 11
#define A 20
#define G 100

int d[N][N];
int tour[A][N+1],best[N+1];

long length[A],bd=2147483647L;

double ph[N][N];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Select next customer using probability */
int selectnode(int u,int visited[])
{
    int j,b=-1;
    double w[N]={0},sum=0,r;

    for(j=0;j<N;j++)
    {
        if(!visited[j])
        {
            w[j]=ph[u][j]/((double)d[u][j]*d[u][j]);

            sum+=w[j];
            b=j;
        }
    }

    /* Roulette wheel selection */
    r=rnd()*sum;

    for(j=0;j<N;j++)
    {
        if(!visited[j])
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
    FILE *fp;

    srand(1);

    printf("Enter 11 x 11 distance matrix:\n");

    /* Input distances and initialize pheromone */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            scanf("%d",&d[i][j]);
            ph[i][j]=1.0;
        }
    }

    fp=fopen("ACO.CSV","w");

    if(fp)
        fprintf(fp,"Iteration,Distance\n");

    printf("\nIteration Best Distance\n");

    for(k=1;k<=G;k++)
    {
        /* Construct tours for all ants */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                visited[j]=0;

            u=0;
            visited[0]=1;
            tour[a][0]=0;
            length[a]=0;

            /* Visit every customer exactly once */
            for(i=1;i<N;i++)
            {
                b=selectnode(u,visited);

                tour[a][i]=b;
                visited[b]=1;

                length[a]+=d[u][b];
                u=b;
            }

            /* Return to warehouse */
            tour[a][N]=0;
            length[a]+=d[u][0];

            /* Update best route */
            if(length[a]<bd)
            {
                bd=length[a];

                for(i=0;i<=N;i++)
                    best[i]=tour[a][i];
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
            q=100.0/length[a];

            for(i=0;i<N;i++)
            {
                u=tour[a][i];
                b=tour[a][i+1];

                ph[u][b]+=q;
                ph[b][u]+=q;
            }
        }

        if(k==1 || k%10==0)
            printf("%d\t%ld\n",k,bd);

        if(fp)
            fprintf(fp,"%d,%ld\n",k,bd);
    }

    if(fp)
        fclose(fp);

    printf("\nOPTIMIZED DELIVERY ROUTE\n");

    for(i=0;i<=N;i++)
    {
        printf("%d",best[i]);

        if(i<N)
            printf(" -> ");
    }

    printf("\nMinimum distance found: %ld km",bd);

    return 0;
}
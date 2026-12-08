#include <stdio.h>
#include <stdlib.h>

#define N 6
#define A 20
#define G 100

int d[N][N],energy[N][N];
int station[N],capacity;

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

/* Select next location */
int selectnode(int u,int visited[],int battery)
{
    int j,b=-1;
    double w[N]={0},sum=0,r;

    for(j=0;j<N;j++)
    {
        if(!visited[j] && d[u][j]>0 &&
           energy[u][j]<=battery)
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
        if(w[j]>0)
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
    int i,j,k,a,u,b,e,di,en;
    int visited[N],battery;

    long totalEnergy=0;
    double q;

    srand(1);

    printf("Enter number of roads: ");
    scanf("%d",&e);

    printf("Enter node1, node2, distance and energy:\n");

    /* Input graph and initialize pheromone */
    for(i=0;i<e;i++)
    {
        scanf("%d%d%d%d",&u,&b,&di,&en);

        d[u][b]=d[b][u]=di;
        energy[u][b]=energy[b][u]=en;

        ph[u][b]=ph[b][u]=1.0;
    }

    printf("Enter charging stations (0 or 1):\n");

    for(i=0;i<N;i++)
        scanf("%d",&station[i]);

    printf("Enter battery capacity: ");
    scanf("%d",&capacity);

    printf("Enter source and destination: ");
    scanf("%d%d",&src,&dest);

    if(capacity<=0 || src<0 || src>=N ||
       dest<0 || dest>=N || src==dest)
    {
        printf("Invalid input!");
        return 0;
    }

    printf("\nIteration Best Distance\n");

    for(k=1;k<=G;k++)
    {
        /* Construct paths for all ants */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                visited[j]=0;

            u=src;
            visited[u]=1;

            battery=capacity;

            path[a][0]=u;
            len[a]=1;
            length[a]=0;

            /* Continue until destination */
            while(u!=dest)
            {
                b=selectnode(u,visited,battery);

                if(b==-1)
                    break;

                path[a][len[a]++]=b;
                visited[b]=1;

                length[a]+=d[u][b];

                /* Consume battery */
                battery-=energy[u][b];

                /* Recharge at charging station */
                if(station[b] && b!=dest)
                    battery=capacity;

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
        printf("\nNo feasible EV route found!");
        return 0;
    }

    printf("\nOPTIMIZED EV ROUTE\n");

    for(i=0;i<blen;i++)
    {
        printf("%d",best[i]);

        if(i<blen-1)
            printf(" -> ");
    }

    /* Display battery and charging details */
    battery=capacity;

    printf("\n\nBATTERY AND CHARGING DETAILS\n");
    printf("Node %d: Battery = %d\n",src,battery);

    for(i=0;i<blen-1;i++)
    {
        u=best[i];
        b=best[i+1];

        battery-=energy[u][b];
        totalEnergy+=energy[u][b];

        printf("Node %d: Battery = %d\n",b,battery);

        if(station[b] && b!=dest)
        {
            battery=capacity;

            printf("Charging at station %d\n",b);
            printf("Battery recharged to %d\n",battery);
        }
    }

    printf("\nMinimum distance found: %ld km",bd);
    printf("\nTotal energy consumed: %ld kWh",totalEnergy);
    printf("\nRemaining battery: %d kWh",battery);

    return 0;
}
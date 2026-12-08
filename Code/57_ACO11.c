#include <stdio.h>
#include <stdlib.h>

#define N 10
#define R 10
#define C 10
#define A 20
#define G 100

int x[N],y[N],radius[N],cost[N];

int ant[A][N],best[N],all[N];

double ph[N][2],fit[A];
double bf=-1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Count selected towers */
int count(int a[])
{
    int i,s=0;

    for(i=0;i<N;i++)
        s+=a[i];

    return s;
}

/* Calculate total installation cost */
long totalcost(int a[])
{
    int i;
    long s=0;

    for(i=0;i<N;i++)
    {
        if(a[i]==1)
            s+=cost[i];
    }

    return s;
}

/* Calculate geographical coverage */
double coverage(int a[],int show)
{
    int i,j,k,covered=0,flag;
    long dx,dy;

    for(i=0;i<R;i++)
    {
        for(j=0;j<C;j++)
        {
            flag=0;

            for(k=0;k<N;k++)
            {
                if(a[k]==1)
                {
                    dx=i-x[k];
                    dy=j-y[k];

                    if(dx*dx+dy*dy<=
                       (long)radius[k]*radius[k])
                    {
                        flag=1;
                        break;
                    }
                }
            }

            if(flag)
                covered++;

            if(show)
            {
                if(flag)
                    printf("* ");
                else
                    printf(". ");
            }
        }

        if(show)
            printf("\n");
    }

    return 100.0*covered/(R*C);
}

/* Fitness function */
double fitness(int a[])
{
    return coverage(a,0)-0.5*totalcost(a);
}

/* Select or exclude a tower */
int selecttower(int j)
{
    double p;

    p=ph[j][1]/(ph[j][0]+ph[j][1]);

    if(rnd()<p)
        return 1;

    return 0;
}

int main(void)
{
    int i,j,k,a;
    double q;

    srand(1);

    printf("Enter x, y, radius and cost");
    printf(" for 10 towers:\n");

    /* Input tower information */
    for(i=0;i<N;i++)
    {
        scanf("%d%d%d%d",&x[i],&y[i],
              &radius[i],&cost[i]);
    }

    /* Initialize pheromone */
    for(j=0;j<N;j++)
    {
        ph[j][0]=1.0;
        ph[j][1]=1.0;

        all[j]=1;
    }

    printf("\nIteration Best Fitness\n");

    for(k=1;k<=G;k++)
    {
        /* Construct tower placement solutions */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                ant[a][j]=selecttower(j);

            /* Ensure at least one tower */
            if(count(ant[a])==0)
                ant[a][rand()%N]=1;

            /* Calculate fitness */
            fit[a]=fitness(ant[a]);

            /* Update best solution */
            if(fit[a]>bf)
            {
                bf=fit[a];

                for(j=0;j<N;j++)
                    best[j]=ant[a][j];
            }
        }

        /* Pheromone evaporation */
        for(j=0;j<N;j++)
        {
            ph[j][0]*=0.5;
            ph[j][1]*=0.5;
        }

        /* Pheromone deposition */
        for(a=0;a<A;a++)
        {
            q=1.0/(101.0-fit[a]);

            for(j=0;j<N;j++)
                ph[j][ant[a][j]]+=q;
        }

        if(k==1 || k%10==0)
            printf("%d\t%.2f\n",k,bf);
    }

    printf("\nOPTIMIZED TOWER PLACEMENT\n");
    printf("Tower\tX\tY\tRadius\tCost\n");

    for(j=0;j<N;j++)
    {
        if(best[j]==1)
        {
            printf("T%d\t%d\t%d\t%d\t%d\n",
                   j+1,x[j],y[j],
                   radius[j],cost[j]);
        }
    }

    printf("\nOPTIMIZED COVERAGE GRID\n");
    coverage(best,1);

    printf("\nPERFORMANCE COMPARISON\n");

    printf("Total possible towers: %d\n",N);

    printf("Selected towers: %d\n",count(best));

    printf("Coverage using all towers: %.2f%%\n",
           coverage(all,0));

    printf("Optimized coverage: %.2f%%\n",
           coverage(best,0));

    printf("Original installation cost: %ld\n",
           totalcost(all));

    printf("Optimized installation cost: %ld\n",
           totalcost(best));

    printf("Cost saved: %ld\n",
           totalcost(all)-totalcost(best));

    printf("Best fitness: %.2f\n",bf);

    return 0;
}
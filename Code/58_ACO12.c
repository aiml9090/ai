#include <stdio.h>
#include <stdlib.h>

#define N 10
#define T 15
#define A 20
#define G 100

int conflict[N][N];

int ant[A][N],best[N];

long fit[A],bf=2147483647L;

double ph[N][T];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Count examination conflicts */
int conflicts(int a[])
{
    int i,j,s=0;

    for(i=0;i<N;i++)
    {
        for(j=i+1;j<N;j++)
        {
            if(conflict[i][j] &&
               a[i]==a[j])
            {
                s++;
            }
        }
    }

    return s;
}

/* Fitness function */
long fitness(int a[])
{
    return 100L*conflicts(a);
}

/* Select time slot using pheromone */
int selectslot(int i)
{
    int j;
    double sum=0,r;

    for(j=0;j<T;j++)
        sum+=ph[i][j];

    r=rnd()*sum;

    for(j=0;j<T;j++)
    {
        r-=ph[i][j];

        if(r<0)
            return j;
    }

    return T-1;
}

int main(void)
{
    int i,j,k,a;
    double q;

    srand(1);

    printf("Enter 10 x 10 conflict matrix:\n");

    /* Input conflict matrix */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
            scanf("%d",&conflict[i][j]);
    }

    /* Initialize pheromone */
    for(i=0;i<N;i++)
    {
        for(j=0;j<T;j++)
            ph[i][j]=1.0;
    }

    printf("\nIteration Best Fitness\n");

    for(k=1;k<=G;k++)
    {
        /* Construct examination timetables */
        for(a=0;a<A;a++)
        {
            for(i=0;i<N;i++)
                ant[a][i]=selectslot(i);

            /* Calculate fitness */
            fit[a]=fitness(ant[a]);

            /* Update best timetable */
            if(fit[a]<bf)
            {
                bf=fit[a];

                for(i=0;i<N;i++)
                    best[i]=ant[a][i];
            }
        }

        /* Pheromone evaporation */
        for(i=0;i<N;i++)
        {
            for(j=0;j<T;j++)
                ph[i][j]*=0.5;
        }

        /* Pheromone deposition */
        for(a=0;a<A;a++)
        {
            q=100.0/(1.0+fit[a]);

            for(i=0;i<N;i++)
                ph[i][ant[a][i]]+=q;
        }

        if(k==1 || k%10==0)
            printf("%d\t%ld\n",k,bf);
    }

    printf("\nOPTIMIZED EXAMINATION TIMETABLE\n");

    printf("Subject\tDay\tSlot\n");

    for(i=0;i<N;i++)
    {
        printf("S%d\t%d\t%d\n",
               i+1,
               best[i]/3+1,
               best[i]%3+1);
    }

    printf("\nTotal examination conflicts: %d",
           conflicts(best));

    printf("\nMinimum fitness found: %ld",bf);

    if(bf==0)
        printf("\nConflict-free timetable generated!");

    return 0;
}
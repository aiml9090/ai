#include <stdio.h>
#include <stdlib.h>

#define N 5
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N];
int mn[N],mx[N],rate[N];
int demand;

long bf=2147483647L;

/* Calculate total generation cost */
long cost(int a[])
{
    int i;
    long s=0;

    for(i=0;i<N;i++)
        s+=(long)a[i]*rate[i];

    return s;
}

/* Maintain total electricity demand */
void repair(int a[])
{
    int i;
    long sum=0;

    for(i=0;i<N;i++)
        sum+=a[i];

    while(sum!=demand)
    {
        i=rand()%N;

        if(sum>demand && a[i]>mn[i])
        {
            a[i]--;
            sum--;
        }

        if(sum<demand && a[i]<mx[i])
        {
            a[i]++;
            sum++;
        }
    }
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return cost(pop[a])<cost(pop[b])?a:b;
}

/* Single-point crossover */
void cross(int a[],int b[],int c[])
{
    int i,k=rand()%(N-1)+1;

    for(i=0;i<N;i++)
        c[i]=i<k?a[i]:b[i];
}

int main(void)
{
    int i,j,g,a,b;
    long f,lo=0,hi=0;

    srand(1);

    printf("Enter min, max and cost of generators:\n");

    for(i=0;i<N;i++)
    {
        scanf("%d%d%d",&mn[i],&mx[i],&rate[i]);

        lo+=mn[i];
        hi+=mx[i];
    }

    printf("Enter electricity demand: ");
    scanf("%d",&demand);

    /* Check demand feasibility */
    if(demand<lo || demand>hi)
    {
        printf("Demand cannot be satisfied!");
        return 0;
    }

    /* Random initial population */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
            pop[i][j]=mn[j]+rand()%
                      (mx[j]-mn[j]+1);

        repair(pop[i]);
    }

    printf("\nGeneration Cost\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=cost(pop[i]);

            if(f<bf)
            {
                bf=f;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

        if(g%10==0)
            printf("%d\t%ld\n",g,bf);

        if(g==G)
            break;

        /* Elitism */
        for(j=0;j<N;j++)
            next[0][j]=best[j];

        for(i=1;i<P;i++)
        {
            /* Selection */
            a=selectp();
            b=selectp();

            /* Crossover */
            cross(pop[a],pop[b],next[i]);

            /* Mutation */
            if(rand()%100<20)
            {
                j=rand()%N;

                next[i][j]=mn[j]+rand()%
                           (mx[j]-mn[j]+1);
            }

            /* Satisfy demand constraint */
            repair(next[i]);
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nOPTIMIZED GENERATION SCHEDULE\n");

    for(i=0;i<N;i++)
        printf("Generator %d: %d MW\n",
               i+1,best[i]);

    printf("\nTotal generation: %d MW",demand);
    printf("\nMinimum cost found: %ld",bf);
    printf("\nBest fitness: %.8f",1.0/(1.0+bf));

    printf("\nAll constraints satisfied!");

    return 0;
}
#include <stdio.h>
#include <stdlib.h>

#define N 4
#define P 20
#define G 100
#define MIN 10
#define MAX 60
#define CYCLE 120

int pop[P][N],next[P][N],best[N];
int traffic[N],initial[N]={30,30,30,30};

double bf=1e30;

/* Calculate average waiting time */
double cost(int a[])
{
    int i;
    double red,s=0,total=0;

    for(i=0;i<N;i++)
    {
        red=CYCLE-a[i];

        s+=traffic[i]*red*red/(2.0*CYCLE);

        total+=traffic[i];
    }

    return s/total;
}

/* Maintain total green duration */
void repair(int a[])
{
    int i,sum=0;

    for(i=0;i<N;i++)
        sum+=a[i];

    while(sum!=CYCLE)
    {
        i=rand()%N;

        if(sum>CYCLE && a[i]>MIN)
        {
            a[i]--;
            sum--;
        }

        if(sum<CYCLE && a[i]<MAX)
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
    double f,old;

    srand(1);

    printf("Enter traffic volume of 4 signals:\n");

    for(i=0;i<N;i++)
        scanf("%d",&traffic[i]);

    old=cost(initial);

    /* Random initial population */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
            pop[i][j]=MIN+rand()%(MAX-MIN+1);

        repair(pop[i]);
    }

    /* Include initial signal timings */
    for(j=0;j<N;j++)
        pop[0][j]=initial[j];

    printf("\nGeneration Waiting Time\n");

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
            printf("%d\t%.2f\n",g,bf);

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
                next[i][j]=MIN+rand()%(MAX-MIN+1);
            }

            /* Satisfy timing constraints */
            repair(next[i]);
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nOPTIMIZED SIGNAL TIMINGS\n");
    printf("Signal\tInitial\tOptimized\n");

    for(i=0;i<N;i++)
        printf("S%d\t%d\t%d\n",
               i+1,initial[i],best[i]);

    printf("\nInitial waiting time: %.2f sec",old);
    printf("\nOptimized waiting time: %.2f sec",bf);
    printf("\nBest fitness: %.5f",1.0/(1.0+bf));

    printf("\nWaiting time reduction: %.2f%%",
           (old-bf)*100.0/old);

    return 0;
}
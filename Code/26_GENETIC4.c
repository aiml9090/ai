#include <stdio.h>
#include <stdlib.h>

#define N 30
#define M 10
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N];

int demand[N],energy[N];
int capacity[M],battery[M],rate[M];

long bf=2147483647L;

/* Calculate energy and penalty */
long cost(int a[])
{
    int i,v;
    long s=0;
    long load[M]={0},power[M]={0};

    for(i=0;i<N;i++)
    {
        v=a[i];

        load[v]+=demand[i];
        power[v]+=(long)energy[i]*rate[v];
    }

    for(v=0;v<M;v++)
    {
        s+=power[v];

        /* Capacity constraint */
        if(load[v]>capacity[v])
            s+=1000L*(load[v]-capacity[v]);

        /* Battery constraint */
        if(power[v]>battery[v])
            s+=1000L*(power[v]-battery[v]);
    }

    return s;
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
    {
        if(i<k)
            c[i]=a[i];
        else
            c[i]=b[i];
    }
}

int main(void)
{
    int i,j,g,a,b,v,valid=1;
    long f,total=0;
    long load[M]={0},power[M]={0};

    srand(1);

    printf("Enter capacity, battery and rate of vehicles:\n");

    for(i=0;i<M;i++)
        scanf("%d%d%d",&capacity[i],
              &battery[i],&rate[i]);

    printf("Enter demand and energy of customers:\n");

    for(i=0;i<N;i++)
        scanf("%d%d",&demand[i],&energy[i]);

    /* Random initial population */
    for(i=0;i<P;i++)
        for(j=0;j<N;j++)
            pop[i][j]=rand()%M;

    printf("\nGeneration Cost Fitness\n");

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
            printf("%d\t%ld\t%.6f\n",
                   g,bf,1.0/(1.0+bf));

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
                next[i][rand()%N]=rand()%M;
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nOPTIMIZED DELIVERY ROUTES\n");

    for(i=0;i<M;i++)
    {
        printf("\nVehicle %d: 0",i+1);

        for(j=0;j<N;j++)
        {
            if(best[j]==i)
            {
                printf(" -> C%d",j+1);

                load[i]+=demand[j];
                power[i]+=(long)energy[j]*rate[i];
            }
        }

        printf(" -> 0");

        printf("\nLoad: %ld/%d",
               load[i],capacity[i]);

        printf("\nEnergy: %ld/%d\n",
               power[i],battery[i]);

        total+=power[i];

        if(load[i]>capacity[i] ||
           power[i]>battery[i])
            valid=0;
    }

    printf("\nTotal energy: %ld",total);
    printf("\nBest fitness: %.6f",1.0/(1.0+bf));

    if(valid)
        printf("\nAll constraints satisfied!");
    else
        printf("\nNo feasible solution found!");

    return 0;
}
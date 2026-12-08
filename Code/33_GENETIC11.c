#include <stdio.h>
#include <stdlib.h>

#define N 4
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N];

float lr[]={0.001,0.01,0.05,0.1};

int layers[]={1,2,3,4};
int neurons[]={16,32,64,128};
int batch[]={16,32,64,128};

float bf=-1;

/* Simulated validation accuracy */
float fitness(int a[])
{
    float acc=98;

    acc-=5*abs(a[0]-1);
    acc-=3*abs(a[1]-1);
    acc-=2*abs(a[2]-2);
    acc-=2*abs(a[3]-1);

    return acc;
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return fitness(pop[a])>fitness(pop[b])?a:b;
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
    int initial[N]={0,0,0,0};
    float f,old;

    srand(1);

    old=fitness(initial);

    /* Random initial population */
    for(i=0;i<P;i++)
        for(j=0;j<N;j++)
            pop[i][j]=rand()%4;

    /* Include initial combination */
    for(j=0;j<N;j++)
        pop[0][j]=initial[j];

    printf("Generation Accuracy\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=fitness(pop[i]);

            if(f>bf)
            {
                bf=f;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

        if(g%10==0)
            printf("%d\t%.2f%%\n",g,bf);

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
                next[i][j]=rand()%4;
            }
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nBEST CHROMOSOME:\n");

    for(i=0;i<N;i++)
        printf("%d ",best[i]);

    printf("\n\nOPTIMIZED HYPERPARAMETERS\n");

    printf("Learning Rate: %.3f\n",
           lr[best[0]]);

    printf("Hidden Layers: %d\n",
           layers[best[1]]);

    printf("Neurons: %d\n",
           neurons[best[2]]);

    printf("Batch Size: %d\n",
           batch[best[3]]);

    printf("\nInitial Simulated Accuracy: %.2f%%",old);

    printf("\nOptimized Simulated Accuracy: %.2f%%",bf);

    printf("\nAccuracy Improvement: %.2f percentage points",
           bf-old);

    return 0;
}
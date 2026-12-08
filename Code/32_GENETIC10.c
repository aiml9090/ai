#include <stdio.h>
#include <stdlib.h>

#define N 20
#define P 20
#define G 100
#define MAX 100

int pop[P][N],next[P][N],best[N];

int data[MAX][N],label[MAX];
int train,test;

double bf=-1e30;

/* Count selected features */
int count(int a[])
{
    int i,s=0;

    for(i=0;i<N;i++)
        s+=a[i];

    return s;
}

/* Classification accuracy using 1-NN */
double accuracy(int a[])
{
    int i,j,k,p,correct=0;
    double d,min,x;

    if(count(a)==0)
        return 0;

    for(i=train;i<train+test;i++)
    {
        min=1e30;
        p=0;

        for(j=0;j<train;j++)
        {
            d=0;

            for(k=0;k<N;k++)
            {
                if(a[k]==1)
                {
                    x=(double)data[i][k]-data[j][k];
                    d+=x*x;
                }
            }

            if(d<min)
            {
                min=d;
                p=j;
            }
        }

        if(label[p]==label[i])
            correct++;
    }

    return 100.0*correct/test;
}

/* Fitness function */
double fitness(int a[])
{
    if(count(a)==0)
        return -1000;

    return accuracy(a)-0.5*count(a);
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
    int i,j,g,a,b,all[N];
    double f;

    srand(1);

    printf("Enter training and validation samples: ");
    scanf("%d%d",&train,&test);

    if(train<=0 || test<=0 ||
       (long)train+test>MAX)
    {
        printf("Invalid sample count!");
        return 0;
    }

    printf("Enter 20 features and class label:\n");

    for(i=0;i<train+test;i++)
    {
        for(j=0;j<N;j++)
            scanf("%d",&data[i][j]);

        scanf("%d",&label[i]);
    }

    /* All features selected */
    for(j=0;j<N;j++)
        all[j]=1;

    /* Random initial population */
    for(i=0;i<P;i++)
        for(j=0;j<N;j++)
            pop[i][j]=rand()%2;

    /* Include all-feature chromosome */
    for(j=0;j<N;j++)
        pop[0][j]=1;

    printf("\nGeneration Fitness\n");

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

            /* Bit-flip mutation */
            if(rand()%100<20)
            {
                j=rand()%N;
                next[i][j]=1-next[i][j];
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

    printf("\n\nSELECTED FEATURES:\n");

    for(i=0;i<N;i++)
        if(best[i]==1)
            printf("F%d ",i+1);

    printf("\n\nBEFORE OPTIMIZATION");
    printf("\nFeatures: %d",N);
    printf("\nAccuracy: %.2f%%",accuracy(all));

    printf("\n\nAFTER OPTIMIZATION");
    printf("\nFeatures: %d",count(best));
    printf("\nAccuracy: %.2f%%",accuracy(best));
    printf("\nBest fitness: %.2f",bf);

    printf("\nFeature reduction: %.2f%%",
           100.0*(N-count(best))/N);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>

#define N 20
#define A 20
#define G 100
#define MAX 100

int data[MAX][N],label[MAX];
int train,test;

int ant[A][N],best[N],all[N];

double ph[N][2],fit[A];
double bf=-1000;

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Count selected features */
int count(int a[])
{
    int i,s=0;

    for(i=0;i<N;i++)
        s+=a[i];

    return s;
}

/* Calculate classification accuracy using 1-NN */
double accuracy(int a[])
{
    int i,j,k,p,correct=0;
    double d,z,md;

    if(count(a)==0)
        return 0;

    for(i=train;i<train+test;i++)
    {
        md=1e30;
        p=0;

        for(j=0;j<train;j++)
        {
            d=0;

            for(k=0;k<N;k++)
            {
                if(a[k]==1)
                {
                    z=(double)data[i][k]-data[j][k];
                    d+=z*z;
                }
            }

            if(d<md)
            {
                md=d;
                p=label[j];
            }
        }

        if(p==label[i])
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

/* Select or exclude a feature */
int selectfeature(int j)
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
    double q,old,newacc;

    srand(1);

    printf("Enter training and validation sample count: ");
    scanf("%d%d",&train,&test);

    if(train<=0 || test<=0 ||
       train>MAX || test>MAX-train)
    {
        printf("Invalid dataset size!");
        return 0;
    }

    printf("Enter 20 features and class label:\n");

    /* Input dataset */
    for(i=0;i<train+test;i++)
    {
        for(j=0;j<N;j++)
            scanf("%d",&data[i][j]);

        scanf("%d",&label[i]);
    }

    /* Initialize pheromone */
    for(j=0;j<N;j++)
    {
        ph[j][0]=1.0;
        ph[j][1]=1.0;

        all[j]=1;
    }

    /* Accuracy using all features */
    old=accuracy(all);

    printf("\nIteration Best Fitness\n");

    for(k=1;k<=G;k++)
    {
        /* Construct feature subsets */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                ant[a][j]=selectfeature(j);

            /* Ensure at least one feature */
            if(count(ant[a])==0)
                ant[a][rand()%N]=1;

            /* Calculate fitness */
            fit[a]=fitness(ant[a]);

            /* Update best feature subset */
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
            q=(fit[a]+10.0)/110.0;

            for(j=0;j<N;j++)
                ph[j][ant[a][j]]+=q;
        }

        if(k==1 || k%10==0)
            printf("%d\t%.2f\n",k,bf);
    }

    printf("\nOPTIMIZED FEATURE SUBSET\n");

    for(j=0;j<N;j++)
    {
        if(best[j]==1)
            printf("F%d ",j+1);
    }

    newacc=accuracy(best);

    printf("\n\nPERFORMANCE COMPARISON\n");

    printf("Total features: %d\n",N);
    printf("Selected features: %d\n",count(best));

    printf("Accuracy using all features: %.2f%%\n",old);

    printf("Accuracy using selected features: %.2f%%\n",
           newacc);

    printf("Accuracy improvement: %.2f percentage points\n",
           newacc-old);

    printf("Feature reduction: %.2f%%\n",
           100.0*(N-count(best))/N);

    printf("Best fitness: %.2f\n",bf);

    return 0;
}
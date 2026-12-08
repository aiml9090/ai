#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 20
#define P 20
#define G 100
#define MAX 100

int data[MAX][N],label[MAX];
int train,test;

int x[P][N],pb[P][N],gb[N];
double v[P][N],pf[P],gf=-1000;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Count selected features */
int count(int a[])
{
    int j,n=0;

    for(j=0;j<N;j++)
        n+=a[j];

    return n;
}

/* Classification accuracy using 1-NN */
double accuracy(int a[])
{
    int i,j,k,pred=0,correct=0;
    double d,best,z;

    if(count(a)==0)
        return 0;

    for(i=train;i<train+test;i++)
    {
        best=1e30;

        for(j=0;j<train;j++)
        {
            d=0;

            for(k=0;k<N;k++)
            {
                if(a[k])
                {
                    z=(double)data[i][k]-data[j][k];
                    d+=z*z;
                }
            }

            if(d<best)
            {
                best=d;
                pred=label[j];
            }
        }

        if(pred==label[i])
            correct++;
    }

    return 100.0*correct/test;
}

/* Calculate fitness */
double fitness(int a[])
{
    if(count(a)==0)
        return -1000;

    return accuracy(a)-0.5*count(a);
}

int main(void)
{
    int i,j,k,all[N];
    double f,r1,r2,s,old;

    srand(1);

    printf("Enter training and validation sample count:\n");
    scanf("%d%d",&train,&test);

    if(train<=0 || test<=0 ||
       train>MAX || test>MAX-train)
    {
        printf("Invalid sample count!");
        return 0;
    }

    printf("Enter dataset with 20 features and class label:\n");

    for(i=0;i<train+test;i++)
    {
        for(j=0;j<N;j++)
            scanf("%d",&data[i][j]);

        scanf("%d",&label[i]);
    }

    /* Initial solution: all features */
    for(j=0;j<N;j++)
        all[j]=1;

    old=accuracy(all);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=rand()%2;
            v[i][j]=rnd()*2-1;

            if(i==0)
                x[i][j]=1;
        }

        pf[i]=-1001;
    }

    printf("\nIteration Fitness\n");

    for(k=0;k<=G;k++)
    {
        /* Evaluate particles */
        for(i=0;i<P;i++)
        {
            f=fitness(x[i]);

            /* Update personal best */
            if(f>pf[i])
            {
                pf[i]=f;

                for(j=0;j<N;j++)
                    pb[i][j]=x[i][j];
            }

            /* Update global best */
            if(f>gf)
            {
                gf=f;

                for(j=0;j<N;j++)
                    gb[j]=x[i][j];
            }
        }

        if(k%10==0)
            printf("%d\t%.2f\n",k,gf);

        if(k==G)
            break;

        /* Update velocity and binary position */
        for(i=0;i<P;i++)
        {
            for(j=0;j<N;j++)
            {
                r1=rnd();
                r2=rnd();

                v[i][j]=0.7*v[i][j]
                +1.5*r1*(pb[i][j]-x[i][j])
                +1.5*r2*(gb[j]-x[i][j]);

                /* Sigmoid function */
                s=1.0/(1.0+exp(-v[i][j]));

                /* Binary position update */
                if(rnd()<s)
                    x[i][j]=1;
                else
                    x[i][j]=0;
            }
        }
    }

    printf("\nOPTIMAL FEATURE SUBSET\n");

    printf("Binary vector: ");

    for(j=0;j<N;j++)
        printf("%d ",gb[j]);

    printf("\nSelected features: ");

    for(j=0;j<N;j++)
        if(gb[j]==1)
            printf("F%d ",j+1);

    printf("\nTotal features: %d",N);

    printf("\nSelected features: %d",count(gb));

    printf("\nExcluded features: %d",N-count(gb));

    printf("\nAccuracy with all features: %.2f%%",old);

    printf("\nAccuracy with selected features: %.2f%%",
           accuracy(gb));

    printf("\nBest fitness: %.2f",gf);

    printf("\nFeature reduction: %.2f%%",
           100.0*(N-count(gb))/N);

    return 0;
}
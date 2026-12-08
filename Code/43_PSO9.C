#include <stdio.h>
#include <stdlib.h>

#define N 4
#define P 20
#define G 100

double lr[]={0.001,0.01,0.05,0.1};

int neurons[]={16,32,64,128};
int batch[]={16,32,64,128};
int layers[]={1,2,3,4};

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=-1;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Simulated validation accuracy */
double fitness(double a[])
{
    int l,n,b,h;
    double acc=98;

    l=(int)(a[0]+0.5);
    n=(int)(a[1]+0.5);
    b=(int)(a[2]+0.5);
    h=(int)(a[3]+0.5);

    acc-=5*abs(l-1);
    acc-=2*abs(n-2);
    acc-=2*abs(b-1);
    acc-=3*abs(h-1);

    return acc;
}

/* Display hyperparameter combination */
void show(double a[])
{
    printf("\nLearning rate: %.3f",
           lr[(int)(a[0]+0.5)]);

    printf("\nHidden neurons: %d",
           neurons[(int)(a[1]+0.5)]);

    printf("\nBatch size: %d",
           batch[(int)(a[2]+0.5)]);

    printf("\nHidden layers: %d",
           layers[(int)(a[3]+0.5)]);

    printf("\nSimulated accuracy: %.2f%%\n",
           fitness(a));
}

int main(void)
{
    int i,j,k;
    double f,r1,r2,old;
    double initial[N]={0,0,0,0};

    srand(1);

    old=fitness(initial);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=rnd()*3;
            v[i][j]=rnd()*2-1;

            if(i==0)
                x[i][j]=initial[j];
        }

        pf[i]=-1;
    }

    printf("Iteration Simulated Accuracy\n");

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
            printf("%d\t%.2f%%\n",k,gf);

        if(k==G)
            break;

        /* Update velocity and position */
        for(i=0;i<P;i++)
        {
            for(j=0;j<N;j++)
            {
                r1=rnd();
                r2=rnd();

                v[i][j]=0.7*v[i][j]
                +1.5*r1*(pb[i][j]-x[i][j])
                +1.5*r2*(gb[j]-x[i][j]);

                x[i][j]+=v[i][j];

                /* Position constraints */
                if(x[i][j]<0)
                    x[i][j]=0;

                if(x[i][j]>3)
                    x[i][j]=3;
            }
        }
    }

    printf("\nBEFORE OPTIMIZATION\n");
    show(initial);

    printf("\nOPTIMIZED HYPERPARAMETERS\n");
    show(gb);

    printf("\nInitial accuracy: %.2f%%",old);
    printf("\nBest accuracy found: %.2f%%",gf);

    printf("\nAccuracy improvement: %.2f percentage points",
           gf-old);

    return 0;
}
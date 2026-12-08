#include <stdio.h>
#include <stdlib.h>

#define N 5
#define P 20
#define G 100

int mn[N],mx[N],rate[N],demand;

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate total generation cost */
double cost(double a[])
{
    int j;
    double s=0;

    for(j=0;j<N;j++)
        s+=a[j]*rate[j];

    return s;
}

/* Maintain generator and demand constraints */
void repair(double a[])
{
    int j;
    double sum=0,d,room;

    for(j=0;j<N;j++)
    {
        if(a[j]<mn[j])
            a[j]=mn[j];

        if(a[j]>mx[j])
            a[j]=mx[j];

        sum+=a[j];
    }

    d=demand-sum;

    for(j=0;j<N;j++)
    {
        if(d>0)
        {
            room=mx[j]-a[j];

            if(room>d)
                room=d;

            a[j]+=room;
            d-=room;
        }
        else if(d<0)
        {
            room=a[j]-mn[j];

            if(room>-d)
                room=-d;

            a[j]-=room;
            d+=room;
        }
    }
}

int main(void)
{
    int i,j,k;
    long low=0,high=0;
    double f,r1,r2,total=0;

    srand(1);

    printf("Enter min, max and cost of generators:\n");

    for(j=0;j<N;j++)
    {
        scanf("%d%d%d",&mn[j],&mx[j],&rate[j]);

        low+=mn[j];
        high+=mx[j];
    }

    printf("Enter electricity demand: ");
    scanf("%d",&demand);

    /* Check whether demand is possible */
    if(demand<low || demand>high)
    {
        printf("Demand cannot be satisfied!");
        return 0;
    }

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=mn[j]+rnd()*(mx[j]-mn[j]);
            v[i][j]=rnd()*10-5;
        }

        repair(x[i]);

        pf[i]=1e30;
    }

    printf("\nIteration Generation Cost\n");

    for(k=0;k<=G;k++)
    {
        /* Evaluate particles */
        for(i=0;i<P;i++)
        {
            f=cost(x[i]);

            /* Update personal best */
            if(f<pf[i])
            {
                pf[i]=f;

                for(j=0;j<N;j++)
                    pb[i][j]=x[i][j];
            }

            /* Update global best */
            if(f<gf)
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
            }

            repair(x[i]);
        }
    }

    printf("\nOPTIMIZED POWER DISTRIBUTION\n");

    for(j=0;j<N;j++)
    {
        printf("Generator %d: %.2f MW\n",
               j+1,gb[j]);

        total+=gb[j];
    }

    printf("\nRequired demand: %d MW",demand);

    printf("\nTotal generation: %.2f MW",total);

    printf("\nMinimum cost found: Rs. %.2f/hour",gf);

    return 0;
}
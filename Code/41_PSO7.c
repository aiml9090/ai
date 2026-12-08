#include <stdio.h>
#include <stdlib.h>

#define N 5
#define P 20
#define G 100

int demand[N],cap1[N],cap2[N];
int low[N],high[N];
double rate1,rate2;

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate total pumping energy */
double cost(double a[])
{
    int j;
    double s=0,q1,q2;

    for(j=0;j<N;j++)
    {
        q1=a[j];
        q2=demand[j]-q1;

        s+=q1*rate1+q2*rate2;
    }

    return s;
}

int main(void)
{
    int i,j,k;
    double f,r1,r2,old;
    double initial[N];
    double total1=0,total2=0;

    srand(1);

    printf("Enter energy rates of two pumps:\n");
    scanf("%lf%lf",&rate1,&rate2);

    printf("Enter demand and two pipeline capacities:\n");

    for(j=0;j<N;j++)
    {
        scanf("%d%d%d",&demand[j],
              &cap1[j],&cap2[j]);

        /* Calculate lower boundary */
        low[j]=demand[j]-cap2[j];

        if(low[j]<0)
            low[j]=0;

        /* Calculate upper boundary */
        high[j]=cap1[j];

        if(high[j]>demand[j])
            high[j]=demand[j];

        /* Check demand feasibility */
        if(low[j]>high[j])
        {
            printf("Water demand cannot be satisfied!");
            return 0;
        }

        initial[j]=(low[j]+high[j])/2.0;
    }

    old=cost(initial);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=low[j]+rnd()*(high[j]-low[j]);
            v[i][j]=rnd()*10-5;

            if(i==0)
                x[i][j]=initial[j];
        }

        pf[i]=1e30;
    }

    printf("\nIteration Pumping Energy\n");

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

                /* Pipeline capacity constraints */
                if(x[i][j]<low[j])
                    x[i][j]=low[j];

                if(x[i][j]>high[j])
                    x[i][j]=high[j];
            }
        }
    }

    printf("\nOPTIMIZED WATER DISTRIBUTION\n");

    printf("Area\tPump1\tPump2\tDemand\n");

    for(j=0;j<N;j++)
    {
        printf("A%d\t%.2f\t%.2f\t%d\n",
               j+1,gb[j],demand[j]-gb[j],
               demand[j]);

        total1+=gb[j];
        total2+=demand[j]-gb[j];
    }

    printf("\nTotal water from Pump 1: %.2f",total1);
    printf("\nTotal water from Pump 2: %.2f",total2);
    printf("\nTotal water supplied: %.2f",total1+total2);

    printf("\nInitial energy: %.2f kWh",old);
    printf("\nMinimum energy found: %.2f kWh",gf);
    printf("\nEnergy saved: %.2f kWh",old-gf);

    printf("\nAll water demands satisfied!");

    return 0;
}
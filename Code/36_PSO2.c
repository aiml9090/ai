#include <stdio.h>
#include <stdlib.h>

#define N 30
#define M 10
#define P 20
#define G 100

int demand[N],energy[N];
int capacity[M],battery[M],rate[M];

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate energy and constraint penalty */
double cost(double a[],int show)
{
    int i,j,valid=1;

    long load[M]={0},power[M]={0};
    long total=0,penalty=0;

    /* Calculate vehicle load and energy */
    for(i=0;i<N;i++)
    {
        j=(int)(a[i]+0.5);

        load[j]+=demand[i];
        power[j]+=(long)energy[i]*rate[j];
    }

    for(j=0;j<M;j++)
    {
        total+=power[j];

        /* Load capacity penalty */
        if(load[j]>capacity[j])
            penalty+=load[j]-capacity[j];

        /* Battery capacity penalty */
        if(power[j]>battery[j])
            penalty+=power[j]-battery[j];

        if(show)
        {
            printf("\nVehicle %d: ",j+1);

            for(i=0;i<N;i++)
                if((int)(a[i]+0.5)==j)
                    printf("C%d ",i+1);

            printf("\nLoad: %ld/%d",
                   load[j],capacity[j]);

            printf("\nEnergy: %ld/%d\n",
                   power[j],battery[j]);
        }
    }

    if(penalty>0)
        valid=0;

    if(show)
    {
        printf("\nTotal energy: %ld",total);
        printf("\nTotal penalty: %ld",penalty);

        if(valid)
            printf("\nAll constraints satisfied!");
        else
            printf("\nConstraints violated!");
    }

    return total+1000.0*penalty;
}

int main(void)
{
    int i,j,k;
    double f,r1,r2,old;
    double initial[N];

    srand(1);

    printf("Enter capacity, battery and rate of vehicles:\n");

    for(i=0;i<M;i++)
        scanf("%d%d%d",&capacity[i],
              &battery[i],&rate[i]);

    printf("Enter package weight and energy of customers:\n");

    for(i=0;i<N;i++)
        scanf("%d%d",&demand[i],&energy[i]);

    /* Initial delivery assignment */
    for(j=0;j<N;j++)
        initial[j]=j%M;

    old=cost(initial,0);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=rnd()*(M-1);
            v[i][j]=rnd()*2-1;
        }

        /* Include initial solution */
        if(i==0)
            for(j=0;j<N;j++)
                x[i][j]=initial[j];

        pf[i]=1e30;
    }

    printf("\nIteration Fitness\n");

    for(k=0;k<=G;k++)
    {
        /* Evaluate particles */
        for(i=0;i<P;i++)
        {
            f=cost(x[i],0);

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

                /* Position constraints */
                if(x[i][j]<0)
                    x[i][j]=0;

                if(x[i][j]>M-1)
                    x[i][j]=M-1;
            }
        }
    }

    printf("\nBEFORE OPTIMIZATION\n");
    cost(initial,1);

    printf("\n\nAFTER OPTIMIZATION\n");
    cost(gb,1);

    printf("\nInitial fitness: %.2f",old);
    printf("\nOptimized fitness: %.2f",gf);

    return 0;
}
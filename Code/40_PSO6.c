#include <stdio.h>
#include <stdlib.h>

#define N 5
#define M 3
#define P 20
#define G 100

int time[N],cap[M],rate[M];

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate production cost and completion time */
double cost(double a[],int show)
{
    int i,j;

    long load[M]={0};
    long total=0,finish=0,penalty=0;

    /* Allocate products to machines */
    for(i=0;i<N;i++)
    {
        j=(int)(a[i]+0.5);

        load[j]+=time[i];
        total+=(long)time[i]*rate[j];
    }

    for(j=0;j<M;j++)
    {
        /* Calculate completion time */
        if(load[j]>finish)
            finish=load[j];

        /* Machine capacity penalty */
        if(load[j]>cap[j])
            penalty+=load[j]-cap[j];

        if(show)
        {
            printf("\nMachine %d: ",j+1);

            for(i=0;i<N;i++)
                if((int)(a[i]+0.5)==j)
                    printf("P%d ",i+1);

            printf("\nTime: %ld/%d hours\n",
                   load[j],cap[j]);
        }
    }

    if(show)
    {
        printf("\nProduction cost: Rs. %ld",total);
        printf("\nCompletion time: %ld hours",finish);
        printf("\nCapacity penalty: %ld",penalty);

        if(penalty==0)
            printf("\nAll constraints satisfied!");
        else
            printf("\nCapacity constraints violated!");
    }

    return total+finish+1000.0*penalty;
}

int main(void)
{
    int i,j,k;
    double f,r1,r2,old;
    double initial[N];

    srand(1);

    printf("Enter capacity and cost of machines:\n");

    for(j=0;j<M;j++)
        scanf("%d%d",&cap[j],&rate[j]);

    printf("Enter processing time of products:\n");

    for(j=0;j<N;j++)
    {
        scanf("%d",&time[j]);
        initial[j]=j%M;
    }

    old=cost(initial,0);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=rnd()*(M-1);
            v[i][j]=rnd()*2-1;

            if(i==0)
                x[i][j]=initial[j];
        }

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

    printf("\n\nOPTIMIZED PRODUCTION PLAN\n");
    cost(gb,1);

    printf("\nInitial fitness: %.2f",old);
    printf("\nOptimized fitness: %.2f",gf);

    return 0;
}
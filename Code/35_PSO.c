#include <stdio.h>
#include <stdlib.h>

#define N 4
#define P 20
#define G 100
#define MIN 10
#define MAX 60
#define CYCLE 120

int traffic[N];

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate average waiting time */
double cost(double a[])
{
    int j;
    double s=0,t=0,r;

    for(j=0;j<N;j++)
    {
        r=CYCLE-a[j];

        s+=traffic[j]*r*r/(2.0*CYCLE);
        t+=traffic[j];
    }

    return s/t;
}

/* Maintain signal timing constraints */
void repair(double a[])
{
    int j;
    double sum=0,d,room;

    for(j=0;j<N;j++)
    {
        if(a[j]<MIN)
            a[j]=MIN;

        if(a[j]>MAX)
            a[j]=MAX;

        sum+=a[j];
    }

    d=CYCLE-sum;

    for(j=0;j<N;j++)
    {
        if(d>0)
        {
            room=MAX-a[j];

            if(room>d)
                room=d;

            a[j]+=room;
            d-=room;
        }
        else if(d<0)
        {
            room=a[j]-MIN;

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
    double f,r1,r2,old;
    double initial[N]={30,30,30,30};

    FILE *fp;

    srand(1);

    printf("Enter traffic volume of 4 signals:\n");

    for(j=0;j<N;j++)
        scanf("%d",&traffic[j]);

    old=cost(initial);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=MIN+rnd()*(MAX-MIN);
            v[i][j]=rnd()*10-5;
        }

        repair(x[i]);

        /* Include initial signal timings */
        if(i==0)
            for(j=0;j<N;j++)
                x[i][j]=initial[j];

        pf[i]=1e30;
    }

    /* Save fitness values for plotting */
    fp=fopen("fitness.csv","w");

    if(fp)
        fprintf(fp,"Iteration,WaitingTime\n");

    printf("\nIteration Waiting Time\n");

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
            printf("%d\t%.6f\n",k,gf);

        if(fp)
            fprintf(fp,"%d,%.6f\n",k,gf);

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

    if(fp)
        fclose(fp);

    printf("\nOPTIMIZED SIGNAL TIMINGS\n");
    printf("Signal\tInitial\tOptimized\n");

    for(j=0;j<N;j++)
        printf("S%d\t%.2f\t%.2f\n",
               j+1,initial[j],gb[j]);

    printf("\nInitial waiting time: %.2f sec",old);

    printf("\nMinimum waiting time: %.2f sec",gf);

    printf("\nWaiting time reduction: %.2f%%",
           100*(old-gf)/old);

    return 0;
}
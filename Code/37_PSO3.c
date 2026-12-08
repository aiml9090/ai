#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 20
#define M 10
#define P 20
#define G 100

int cpu[N],mem[N];
int cc[M],mc[M];

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=1e30;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate resource utilization and fitness */
double cost(double a[],int show)
{
    int i,j;

    long c[M]={0},m[M]={0};
    long penalty=0;

    double u[M],w[M];
    double ac=0,am=0,s=0;

    /* Allocate tasks to VMs */
    for(i=0;i<N;i++)
    {
        j=(int)(a[i]+0.5);

        c[j]+=cpu[i];
        m[j]+=mem[i];
    }

    /* Calculate utilization and penalty */
    for(j=0;j<M;j++)
    {
        u[j]=100.0*c[j]/cc[j];
        w[j]=100.0*m[j]/mc[j];

        ac+=u[j];
        am+=w[j];

        if(c[j]>cc[j])
            penalty+=c[j]-cc[j];

        if(m[j]>mc[j])
            penalty+=m[j]-mc[j];
    }

    /* Average utilization */
    ac/=M;
    am/=M;

    for(j=0;j<M;j++)
    {
        /* Load imbalance */
        s+=fabs(u[j]-ac);
        s+=fabs(w[j]-am);

        /* CPU and memory mismatch */
        s+=fabs(u[j]-w[j]);

        if(show)
        {
            printf("\nVM %d: ",j+1);

            for(i=0;i<N;i++)
                if((int)(a[i]+0.5)==j)
                    printf("T%d ",i+1);

            printf("\nCPU: %.2f%%",u[j]);
            printf("\nMemory: %.2f%%\n",w[j]);
        }
    }

    if(show)
    {
        printf("\nAverage CPU: %.2f%%",ac);
        printf("\nAverage Memory: %.2f%%",am);
        printf("\nImbalance and mismatch: %.2f",s);
        printf("\nCapacity penalty: %ld",penalty);

        if(penalty==0)
            printf("\nAll constraints satisfied!");
        else
            printf("\nCapacity constraints violated!");
    }

    return s+1000.0*penalty;
}

int main(void)
{
    int i,j,k;
    double f,r1,r2,old;
    double initial[N];

    srand(1);

    printf("Enter CPU and memory capacity of VMs:\n");

    for(i=0;i<M;i++)
        scanf("%d%d",&cc[i],&mc[i]);

    printf("Enter CPU and memory requirements of tasks:\n");

    for(i=0;i<N;i++)
        scanf("%d%d",&cpu[i],&mem[i]);

    /* Initial task allocation */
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

        /* Include initial allocation */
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
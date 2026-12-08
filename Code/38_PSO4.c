#include <stdio.h>
#include <stdlib.h>

#define S 10
#define N 20
#define P 20
#define G 100
#define SIZE 10
#define R 2

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=-1;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate coverage percentage */
double fitness(double a[])
{
    int i,j,k,covered=0;
    double dx,dy;

    for(i=0;i<SIZE;i++)
    {
        for(j=0;j<SIZE;j++)
        {
            for(k=0;k<N;k+=2)
            {
                dx=i-a[k];
                dy=j-a[k+1];

                if(dx*dx+dy*dy<=R*R)
                {
                    covered++;
                    break;
                }
            }
        }
    }

    return 100.0*covered/(SIZE*SIZE);
}

int main(void)
{
    int i,j,k;
    double f,r1,r2,old;

    srand(1);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=rnd()*(SIZE-1);
            v[i][j]=rnd()*2-1;
        }

        pf[i]=-1;
    }

    old=fitness(x[0]);

    printf("Iteration Coverage\n");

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

                /* Boundary constraints */
                if(x[i][j]<0)
                    x[i][j]=0;

                if(x[i][j]>SIZE-1)
                    x[i][j]=SIZE-1;
            }
        }
    }

    printf("\nOPTIMIZED SENSOR POSITIONS\n");

    for(i=0;i<S;i++)
    {
        printf("Sensor %d: (%.4f, %.4f)\n",
               i+1,gb[2*i],gb[2*i+1]);
    }

    printf("\nTotal sensors: %d",S);

    printf("\nTotal grid cells: %d",SIZE*SIZE);

    printf("\nCovered cells: %.0f",
           gf*SIZE*SIZE/100.0);

    printf("\nInitial coverage: %.2f%%",old);

    printf("\nMaximum coverage found: %.2f%%",gf);

    printf("\nCoverage improvement: %.2f percentage points",
           gf-old);

    return 0;
}
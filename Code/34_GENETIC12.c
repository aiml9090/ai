#include <stdio.h>
#include <stdlib.h>

#define N 10
#define P 20
#define G 100
#define SIZE 10
#define R 2
#define CR 5

int pop[P][N],next[P][N],best[N];

double bf=-1e30;

/* Squared distance between positions */
int dist(int a,int b)
{
    int x=a/SIZE-b/SIZE;
    int y=a%SIZE-b%SIZE;

    return x*x+y*y;
}

/* Calculate fitness */
double fitness(int a[],int show)
{
    int i,j,k,p,c;
    int sensors=0,covered=0,overlap=0;
    int disconnected=0,first=-1;
    int reach[N]={0};
    double coverage;

    /* Count active sensors */
    for(i=0;i<N;i++)
    {
        if(a[i]>=0)
        {
            sensors++;

            if(first==-1)
                first=i;
        }
    }

    if(sensors==0)
        return -1000;

    /* Calculate coverage and overlap */
    for(p=0;p<SIZE*SIZE;p++)
    {
        c=0;

        for(i=0;i<N;i++)
        {
            if(a[i]>=0 &&
               dist(p,a[i])<=R*R)
                c++;
        }

        if(c>0)
            covered++;

        if(c>1)
            overlap+=c-1;
    }

    /* Check communication connectivity */
    reach[first]=1;

    for(k=0;k<N;k++)
    {
        for(i=0;i<N;i++)
        {
            if(reach[i])
            {
                for(j=0;j<N;j++)
                {
                    if(a[j]>=0 &&
                       dist(a[i],a[j])<=CR*CR)
                        reach[j]=1;
                }
            }
        }
    }

    for(i=0;i<N;i++)
        if(a[i]>=0 && !reach[i])
            disconnected++;

    coverage=100.0*covered/(SIZE*SIZE);

    if(show)
    {
        printf("\nActive sensors: %d",sensors);
        printf("\nCovered cells: %d",covered);
        printf("\nCoverage: %.2f%%",coverage);
        printf("\nOverlap: %d",overlap);
        printf("\nDisconnected sensors: %d",
               disconnected);
    }

    return coverage-2*sensors
           -0.5*overlap-100*disconnected;
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return fitness(pop[a],0)>
           fitness(pop[b],0)?a:b;
}

/* Single-point crossover */
void cross(int a[],int b[],int c[])
{
    int i,k=rand()%(N-1)+1;

    for(i=0;i<N;i++)
        c[i]=i<k?a[i]:b[i];
}

int main(void)
{
    int i,j,g,a,b;
    double f;

    srand(1);

    /* Random initial population */
    for(i=0;i<P;i++)
        for(j=0;j<N;j++)
            pop[i][j]=rand()%101-1;

    printf("Generation Fitness\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=fitness(pop[i],0);

            if(f>bf)
            {
                bf=f;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

        if(g%10==0)
            printf("%d\t%.2f\n",g,bf);

        if(g==G)
            break;

        /* Elitism */
        for(j=0;j<N;j++)
            next[0][j]=best[j];

        for(i=1;i<P;i++)
        {
            /* Selection */
            a=selectp();
            b=selectp();

            /* Crossover */
            cross(pop[a],pop[b],next[i]);

            /* Mutation */
            if(rand()%100<20)
            {
                j=rand()%N;

                if(rand()%5==0)
                    next[i][j]=-1;
                else
                    next[i][j]=rand()%100;
            }
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nOPTIMIZED SENSOR POSITIONS\n");

    for(i=0;i<N;i++)
    {
        if(best[i]>=0)
            printf("Sensor %d: (%d,%d)\n",
                   i+1,best[i]/SIZE,
                   best[i]%SIZE);
    }

    fitness(best,1);

    printf("\nBest fitness: %.2f",bf);

    return 0;
}
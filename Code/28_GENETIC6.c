#include <stdio.h>
#include <stdlib.h>

#define N 20
#define M 10
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N],initial[N];
int cpu[N],mem[N],cc[M],mc[M];

long bf=2147483647L;

/* Calculate resource utilization cost */
long cost(int a[],int show)
{
    int i,v;

    long c[M]={0},m[M]={0};
    long u[M],w[M];
    long ac=0,am=0,s=0,over=0;

    /* Calculate resource usage */
    for(i=0;i<N;i++)
    {
        v=a[i];
        c[v]+=cpu[i];
        m[v]+=mem[i];
    }

    for(v=0;v<M;v++)
    {
        u[v]=100L*c[v]/cc[v];
        w[v]=100L*m[v]/mc[v];

        ac+=u[v];
        am+=w[v];

        /* Overload penalty */
        if(c[v]>cc[v])
            over+=c[v]-cc[v];

        if(m[v]>mc[v])
            over+=m[v]-mc[v];
    }

    /* Average utilization */
    ac/=M;
    am/=M;

    for(v=0;v<M;v++)
    {
        /* Load imbalance and resource mismatch */
        s+=labs(u[v]-ac)+labs(w[v]-am);
        s+=labs(u[v]-w[v]);

        if(show)
            printf("VM%d\t%ld%%\t%ld%%\n",
                   v+1,u[v],w[v]);
    }

    if(show)
        printf("Total overload: %ld\n",over);

    return s+1000L*over;
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return cost(pop[a],0)<cost(pop[b],0)?a:b;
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
    int i,j,g,a,b,v;
    long f;

    srand(1);

    printf("Enter CPU and memory capacity of VMs:\n");

    for(i=0;i<M;i++)
        scanf("%d%d",&cc[i],&mc[i]);

    printf("Enter CPU and memory requirements of tasks:\n");

    for(i=0;i<N;i++)
        scanf("%d%d",&cpu[i],&mem[i]);

    /* Random initial population */
    for(i=0;i<P;i++)
        for(j=0;j<N;j++)
            pop[i][j]=rand()%M;

    /* Save initial allocation */
    for(j=0;j<N;j++)
        initial[j]=pop[0][j];

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=cost(pop[i],0);

            if(f<bf)
            {
                bf=f;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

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
                next[i][j]=rand()%M;
            }
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nBEFORE OPTIMIZATION\n");
    printf("VM\tCPU\tMemory\n");
    f=cost(initial,1);
    printf("Initial cost: %ld\n",f);

    printf("\nAFTER OPTIMIZATION\n");
    printf("VM\tCPU\tMemory\n");
    cost(best,1);

    printf("\nOPTIMIZED TASK ALLOCATION\n");

    for(v=0;v<M;v++)
    {
        printf("VM%d: ",v+1);

        for(i=0;i<N;i++)
            if(best[i]==v)
                printf("T%d ",i+1);

        printf("\n");
    }

    printf("\nFinal cost: %ld",bf);
    printf("\nBest fitness: %.6f",1.0/(1.0+bf));

    return 0;
}
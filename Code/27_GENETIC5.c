#include <stdio.h>
#include <stdlib.h>

#define N 15
#define J 5
#define M 3
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N];

int machine[J][M],duration[J][M];
int avail[M];

long bf=2147483647L;

/* Calculate makespan */
long cost(int a[],int show)
{
    int i,j,o,m;
    int count[J]={0};

    long jt[J]={0},mt[M];
    long start,end,s=0;

    for(i=0;i<M;i++)
        mt[i]=avail[i];

    for(i=0;i<N;i++)
    {
        j=a[i];
        o=count[j]++;
        m=machine[j][o];

        start=jt[j]>mt[m]?jt[j]:mt[m];

        end=start+duration[j][o];

        jt[j]=end;
        mt[m]=end;

        if(end>s)
            s=end;

        if(show)
            printf("J%d-O%d\tM%d\t%ld\t%ld\n",
                   j+1,o+1,m+1,start,end);
    }

    return s;
}

/* Swap two values */
void swap(int *a,int *b)
{
    int t=*a;
    *a=*b;
    *b=t;
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return cost(pop[a],0)<cost(pop[b],0)?a:b;
}

/* Job-based crossover */
void cross(int a[],int b[],int c[])
{
    int i,k=0,j=rand()%J;

    /* Preserve selected product */
    for(i=0;i<N;i++)
    {
        if(a[i]==j)
            c[i]=j;
        else
            c[i]=-1;
    }

    /* Fill remaining positions */
    for(i=0;i<N;i++)
    {
        if(b[i]!=j)
        {
            while(c[k]!=-1)
                k++;

            c[k]=b[i];
        }
    }
}

int main(void)
{
    int i,j,g,a,b,u,v;
    long f;

    srand(1);

    printf("Enter machine availability times:\n");

    for(i=0;i<M;i++)
        scanf("%d",&avail[i]);

    printf("Enter machine and duration of operations:\n");

    for(i=0;i<J;i++)
    {
        for(j=0;j<M;j++)
        {
            printf("J%d-O%d: ",i+1,j+1);

            scanf("%d%d",&machine[i][j],
                  &duration[i][j]);

            machine[i][j]--;
        }
    }

    /* Generate random population */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
            pop[i][j]=j/3;

        for(j=N-1;j>0;j--)
            swap(&pop[i][j],
                 &pop[i][rand()%(j+1)]);
    }

    printf("\nGeneration Makespan Fitness\n");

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

        if(g%10==0)
            printf("%d\t%ld\t%.5f\n",
                   g,bf,1.0/(1.0+bf));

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
                u=rand()%N;
                v=rand()%N;

                swap(&next[i][u],&next[i][v]);
            }
        }

        /* Replace population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nBEST CHROMOSOME:\n");

    for(i=0;i<N;i++)
        printf("J%d ",best[i]+1);

    printf("\n\nOPTIMIZED PRODUCTION SCHEDULE\n");
    printf("Operation Machine Start End\n");

    cost(best,1);

    printf("\nMinimum makespan found: %ld",bf);
    printf("\nBest fitness: %.5f",1.0/(1.0+bf));

    return 0;
}
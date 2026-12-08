#include <stdio.h>
#include <stdlib.h>

#define N 10
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N];
int x[N+1],y[N+1];

long d[N+1][N+1],bd=2147483647L;

/* Calculate total route distance */
long cost(int a[])
{
    int i,p=0;
    long s=0;

    for(i=0;i<N;i++)
    {
        s+=d[p][a[i]];
        p=a[i];
    }

    return s+d[p][0];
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

    return cost(pop[a])<cost(pop[b])?a:b;
}

/* Order Crossover (OX) */
void cross(int a[],int b[],int c[])
{
    int l=rand()%N,r=rand()%N;
    int i,k,v,used[N+1]={0};

    if(l>r)
        swap(&l,&r);

    for(i=l;i<=r;i++)
    {
        c[i]=a[i];
        used[a[i]]=1;
    }

    k=(r+1)%N;

    for(i=0;i<N;i++)
    {
        v=b[(r+1+i)%N];

        if(!used[v])
        {
            c[k]=v;
            k=(k+1)%N;
        }
    }
}

int main(void)
{
    int i,j,g,a,b,k;
    long z;

    srand(1);

    printf("Enter warehouse and customer coordinates:\n");

    for(i=0;i<=N;i++)
        scanf("%d%d",&x[i],&y[i]);

    /* Distance matrix */
    for(i=0;i<=N;i++)
        for(j=0;j<=N;j++)
            d[i][j]=labs((long)x[i]-x[j])
                   +labs((long)y[i]-y[j]);

    /* Random initial population */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
            pop[i][j]=j+1;

        for(j=N-1;j>0;j--)
            swap(&pop[i][j],
                 &pop[i][rand()%(j+1)]);
    }

    printf("\nGeneration Distance Fitness\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            z=cost(pop[i]);

            if(z<bd)
            {
                bd=z;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

        if(g%10==0)
            printf("%d\t%ld\t%.5f\n",
                   g,bd,1.0/(1.0+bd));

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

            /* Swap mutation: 20% probability */
            if(rand()%100<20)
                swap(&next[i][rand()%N],
                     &next[i][rand()%N]);
        }

        /* Replace old population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nBEST ROUTE:\n0");

    for(k=0;k<N;k++)
        printf(" -> %d",best[k]);

    printf(" -> 0");

    printf("\nMinimum distance found: %ld",bd);

    return 0;
}
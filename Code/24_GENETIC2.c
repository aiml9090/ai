#include <stdio.h>
#include <stdlib.h>

#define N 8
#define P 20
#define G 100

int pop[P][N],next[P][N],best[N];
int skill[N],req[N],bf=-1;

/* Fitness function */
int fitness(int a[])
{
    int i,s=0;

    for(i=0;i<N;i++)
        s+=10-abs(skill[i]-req[a[i]]);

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

    return fitness(pop[a])>fitness(pop[b])?a:b;
}

/* Order Crossover */
void cross(int a[],int b[],int c[])
{
    int l=rand()%N,r=rand()%N;
    int i,k,v,used[N]={0};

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
    int i,j,g,a,b,f,u,v;

    srand(1);

    printf("Enter employee skill levels:\n");

    for(i=0;i<N;i++)
        scanf("%d",&skill[i]);

    printf("Enter task skill requirements:\n");

    for(i=0;i<N;i++)
        scanf("%d",&req[i]);

    /* Generate random population */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
            pop[i][j]=j;

        for(j=N-1;j>0;j--)
            swap(&pop[i][j],
                 &pop[i][rand()%(j+1)]);
    }

    printf("\nGeneration Fitness\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=fitness(pop[i]);

            if(f>bf)
            {
                bf=f;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

        if(g%10==0)
            printf("%d\t%d\n",g,bf);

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

        /* Replace old population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nBEST EMPLOYEE-TASK ALLOCATION\n");

    for(i=0;i<N;i++)
        printf("Employee %d -> Task %d\n",
               i+1,best[i]+1);

    printf("\nMaximum productivity score: %d",bf);

    return 0;
}
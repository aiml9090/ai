#include <stdio.h>
#include <stdlib.h>

#define N 10
#define P 20
#define G 100

int d[N][N],src,dest;
int visited[N];

/* Chromosome structure */
struct route
{
    int path[N];
    int len;
};

struct route pop[P],next[P],best;

long bf=2147483647L;

/* Calculate routing cost */
long cost(struct route a)
{
    int i;
    long s=0;

    for(i=0;i<a.len-1;i++)
        s+=d[a.path[i]][a.path[i+1]];

    return s;
}

/* Generate random valid path using DFS */
int dfs(int u,struct route *a)
{
    int i,v,k=rand()%N;

    visited[u]=1;
    a->path[a->len++]=u;

    if(u==dest)
        return 1;

    for(i=0;i<N;i++)
    {
        v=(k+i)%N;

        if(d[u][v]>0 && !visited[v])
            if(dfs(v,a))
                return 1;
    }

    a->len--;
    visited[u]=0;

    return 0;
}

/* Generate initial chromosome */
int generate(struct route *a)
{
    int i;

    for(i=0;i<N;i++)
        visited[i]=0;

    a->len=0;

    return dfs(src,a);
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return cost(pop[a])<cost(pop[b])?a:b;
}

/* Common-node crossover */
void cross(struct route a,struct route b,
           struct route *c)
{
    int i,j,k,x;
    int used[N]={0};

    *c=a;

    if(a.len<3)
        return;

    x=rand()%(a.len-2)+1;

    /* Find common router */
    for(j=1;j<b.len-1;j++)
        if(a.path[x]==b.path[j])
            break;

    if(j==b.len-1)
        return;

    c->len=0;

    /* Copy first parent's prefix */
    for(i=0;i<=x;i++)
    {
        c->path[c->len++]=a.path[i];
        used[a.path[i]]=1;
    }

    /* Copy second parent's suffix */
    for(k=j+1;k<b.len;k++)
    {
        if(used[b.path[k]])
        {
            *c=a;
            return;
        }

        c->path[c->len++]=b.path[k];
        used[b.path[k]]=1;
    }
}

/* Mutation: regenerate part of route */
void mutate(struct route *a)
{
    int i,k,u;
    struct route temp;

    if(a->len<2)
        return;

    temp=*a;
    k=rand()%(a->len-1);
    u=a->path[k];

    for(i=0;i<N;i++)
        visited[i]=0;

    for(i=0;i<k;i++)
        visited[a->path[i]]=1;

    a->len=k;

    if(!dfs(u,a))
        *a=temp;
}

int main(void)
{
    int i,j,g,a,b,e,u,v,w;
    long f;

    srand(1);

    printf("Enter number of links: ");
    scanf("%d",&e);

    printf("Enter source, destination and cost of links:\n");

    for(i=0;i<e;i++)
    {
        scanf("%d%d%d",&u,&v,&w);

        d[u][v]=w;
        d[v][u]=w;
    }

    printf("Enter source and destination router: ");
    scanf("%d%d",&src,&dest);

    /* Generate random population */
    for(i=0;i<P;i++)
    {
        if(!generate(&pop[i]))
        {
            printf("No path exists!");
            return 0;
        }
    }

    printf("\nGeneration Cost\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=cost(pop[i]);

            if(f<bf)
            {
                bf=f;
                best=pop[i];
            }
        }

        if(g%10==0)
            printf("%d\t%ld\n",g,bf);

        if(g==G)
            break;

        /* Elitism */
        next[0]=best;

        for(i=1;i<P;i++)
        {
            /* Selection */
            a=selectp();
            b=selectp();

            /* Crossover */
            cross(pop[a],pop[b],&next[i]);

            /* Mutation */
            if(rand()%100<20)
                mutate(&next[i]);
        }

        /* Replace population */
        for(i=0;i<P;i++)
            pop[i]=next[i];
    }

    printf("\nOPTIMIZED NETWORK PATH:\n");

    for(j=0;j<best.len;j++)
    {
        printf("%d",best.path[j]);

        if(j<best.len-1)
            printf(" -> ");
    }

    printf("\nMinimum routing cost found: %ld",bf);
    printf("\nBest fitness: %.5f",1.0/(1.0+bf));

    return 0;
}
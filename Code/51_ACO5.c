#include <stdio.h>
#include <stdlib.h>

#define N 10
#define M 5
#define A 20
#define G 100

int machine[N],duration[N],pre[N];

int tour[A][N+1],best[N+1];

long length[A],bd=2147483647L;

double ph[N+1][N+1];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Select next eligible job */
int selectnode(int u,int visited[])
{
    int j,b=-1;
    double w[N]={0},sum=0,r;

    for(j=0;j<N;j++)
    {
        if(!visited[j] &&
          (pre[j]==-1 || visited[pre[j]]))
        {
            w[j]=ph[u][j]/
                 ((double)duration[j]*duration[j]);

            sum+=w[j];
            b=j;
        }
    }

    if(b==-1)
        return -1;

    /* Roulette wheel selection */
    r=rnd()*sum;

    for(j=0;j<N;j++)
    {
        if(w[j]>0)
        {
            r-=w[j];

            if(r<0)
                return j;
        }
    }

    return b;
}

/* Calculate production completion time */
long cost(int a[],int show)
{
    int i,j,m;
    long mt[M]={0},end[N]={0};
    long start,s=0;

    for(i=1;i<=N;i++)
    {
        j=a[i];
        m=machine[j];

        start=mt[m];

        /* Check job dependency */
        if(pre[j]!=-1 && end[pre[j]]>start)
            start=end[pre[j]];

        end[j]=start+duration[j];

        mt[m]=end[j];

        if(end[j]>s)
            s=end[j];

        if(show)
        {
            printf("J%d\tM%d\t%ld\t%ld\n",
                   j+1,m+1,start,end[j]);
        }
    }

    return s;
}

int main(void)
{
    int i,j,k,a,u,b,visited[N];
    double q;

    srand(1);

    printf("Enter machine, processing time");
    printf(" and predecessor for each job:\n");

    /* Input job information */
    for(i=0;i<N;i++)
    {
        scanf("%d%d%d",&machine[i],
              &duration[i],&pre[i]);

        machine[i]--;
        pre[i]--;
    }

    /* Initialize pheromone */
    for(i=0;i<=N;i++)
    {
        for(j=0;j<=N;j++)
            ph[i][j]=1.0;
    }

    printf("\nIteration Best Time\n");

    for(k=1;k<=G;k++)
    {
        /* Construct job sequences */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                visited[j]=0;

            u=N;
            tour[a][0]=N;

            for(i=1;i<=N;i++)
            {
                b=selectnode(u,visited);

                if(b==-1)
                    break;

                tour[a][i]=b;
                visited[b]=1;

                u=b;
            }

            /* Discard incomplete sequences */
            if(i<=N)
            {
                length[a]=0;
                continue;
            }

            /* Calculate makespan */
            length[a]=cost(tour[a],0);

            /* Update best sequence */
            if(length[a]<bd)
            {
                bd=length[a];

                for(i=0;i<=N;i++)
                    best[i]=tour[a][i];
            }
        }

        /* Pheromone evaporation */
        for(i=0;i<=N;i++)
        {
            for(j=0;j<=N;j++)
                ph[i][j]*=0.5;
        }

        /* Pheromone deposition */
        for(a=0;a<A;a++)
        {
            if(length[a]==0)
                continue;

            q=100.0/length[a];

            for(i=0;i<N;i++)
            {
                u=tour[a][i];
                b=tour[a][i+1];

                ph[u][b]+=q;
            }
        }

        if(k==1 || k%10==0)
        {
            if(bd==2147483647L)
                printf("%d\tNo schedule\n",k);
            else
                printf("%d\t%ld\n",k,bd);
        }
    }

    if(bd==2147483647L)
    {
        printf("\nNo valid schedule found!");
        return 0;
    }

    printf("\nOPTIMIZED JOB SEQUENCE\n");

    for(i=1;i<=N;i++)
    {
        printf("J%d",best[i]+1);

        if(i<N)
            printf(" -> ");
    }

    printf("\n\nPRODUCTION SCHEDULE\n");
    printf("Job\tMachine\tStart\tEnd\n");

    cost(best,1);

    printf("\nMinimum production time found: %ld",bd);

    return 0;
}
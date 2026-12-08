#include <stdio.h>
#include <stdlib.h>

#define R 5
#define C 5
#define N 25
#define A 20
#define G 100

int grid[R][C];
int path[A][N],best[N];
int len[A],blen=0;

int src,dest,bt=32767;

double ph[N][N];

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Check valid movement */
int valid(int u,int j)
{
    int r=u/C,c=u%C;
    int x=j/C,y=j%C;

    return grid[x][y]==0 &&
           abs(r-x)+abs(c-y)==1;
}

/* Manhattan distance */
int heuristic(int j)
{
    return abs(j/C-dest/C)+
           abs(j%C-dest%C);
}

/* Select next cell */
int selectnode(int u,int visited[])
{
    int j,b=-1,h;
    double w[N]={0},sum=0,r;

    for(j=0;j<N;j++)
    {
        if(!visited[j] && valid(u,j))
        {
            h=1+heuristic(j);

            w[j]=ph[u][j]/((double)h*h);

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

int main(void)
{
    int i,j,k,a,u,b,visited[N];
    int sx,sy,gx,gy;
    double q;

    srand(1);

    printf("Enter 5 x 5 warehouse grid:\n");

    for(i=0;i<R;i++)
        for(j=0;j<C;j++)
            scanf("%d",&grid[i][j]);

    printf("Enter starting coordinates: ");
    scanf("%d%d",&sx,&sy);

    printf("Enter destination coordinates: ");
    scanf("%d%d",&gx,&gy);

    if(sx<0 || sx>=R || sy<0 || sy>=C ||
       gx<0 || gx>=R || gy<0 || gy>=C)
    {
        printf("Invalid coordinates!");
        return 0;
    }

    if(grid[sx][sy]!=0 || grid[gx][gy]!=0)
    {
        printf("Start or destination is blocked!");
        return 0;
    }

    /* Convert coordinates into node numbers */
    src=sx*C+sy;
    dest=gx*C+gy;

    /* Initialize pheromone */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(grid[i/C][i%C]==0 && valid(i,j))
                ph[i][j]=1.0;
        }
    }

    printf("\nIteration Best Path Length\n");

    for(k=1;k<=G;k++)
    {
        /* Construct paths for all ants */
        for(a=0;a<A;a++)
        {
            for(j=0;j<N;j++)
                visited[j]=0;

            u=src;
            visited[u]=1;

            path[a][0]=u;
            len[a]=1;

            /* Move until destination */
            while(u!=dest)
            {
                b=selectnode(u,visited);

                if(b==-1)
                    break;

                path[a][len[a]++]=b;
                visited[b]=1;

                u=b;
            }

            /* Discard unsuccessful paths */
            if(u!=dest)
            {
                len[a]=0;
                continue;
            }

            /* Update best path */
            if(len[a]-1<bt)
            {
                bt=len[a]-1;
                blen=len[a];

                for(i=0;i<blen;i++)
                    best[i]=path[a][i];
            }
        }

        /* Pheromone evaporation */
        for(i=0;i<N;i++)
        {
            for(j=0;j<N;j++)
                ph[i][j]*=0.5;
        }

        /* Pheromone deposition */
        for(a=0;a<A;a++)
        {
            if(len[a]<=1)
                continue;

            q=100.0/(len[a]-1);

            for(i=0;i<len[a]-1;i++)
            {
                u=path[a][i];
                b=path[a][i+1];

                ph[u][b]+=q;
                ph[b][u]+=q;
            }
        }

        if(k==1 || k%10==0)
        {
            if(blen>0)
                printf("%d\t%d\n",k,bt);
            else
                printf("%d\tNo path found\n",k);
        }
    }

    if(blen==0)
    {
        printf("\nNo feasible path found!");
        return 0;
    }

    printf("\nOPTIMIZED ROBOT PATH\n");

    for(i=0;i<blen;i++)
    {
        u=best[i];

        printf("(%d,%d)",u/C,u%C);

        if(i<blen-1)
            printf(" -> ");

        /* Mark path on grid */
        grid[u/C][u%C]=2;
    }

    printf("\n\nWAREHOUSE GRID\n");

    for(i=0;i<R;i++)
    {
        for(j=0;j<C;j++)
        {
            u=i*C+j;

            if(u==src)
                printf("S ");
            else if(u==dest)
                printf("G ");
            else if(grid[i][j]==1)
                printf("# ");
            else if(grid[i][j]==2)
                printf("* ");
            else
                printf(". ");
        }

        printf("\n");
    }

    printf("\nMinimum path length found: %d steps",bt);

    return 0;
}
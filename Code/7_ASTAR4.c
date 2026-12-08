#include <stdio.h>
#include <stdlib.h>

#define N 6
#define INF 9999

int grid[N][N];
int g[N][N],h[N][N];
int open[N][N],closed[N][N];
int px[N][N],py[N][N];

int dx[4]={-1,1,0,0};
int dy[4]={0,0,-1,1};

int sx,sy,gx,gy;

/* Manhattan distance */
int heuristic(int x,int y)
{
    return abs(x-gx)+abs(y-gy);
}

/* Check valid cell */
int valid(int x,int y)
{
    return x>=0 && x<N &&
           y>=0 && y<N &&
           grid[x][y]==0;
}

/* Display OPEN and CLOSED lists */
void show(void)
{
    int i,j;

    printf("OPEN: ");

    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            if(open[i][j])
                printf("(%d,%d)[%d] ",
                       i,j,g[i][j]+h[i][j]);

    printf("\nCLOSED: ");

    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            if(closed[i][j])
                printf("(%d,%d) ",i,j);

    printf("\n");
}

/* Print optimal path */
void printpath(int x,int y)
{
    if(x==sx && y==sy)
    {
        printf("(%d,%d)",x,y);
        return;
    }

    printpath(px[x][y],py[x][y]);

    printf(" -> (%d,%d)",x,y);

    grid[x][y]=2;
}

int main(void)
{
    int i,j,k,x,y,nx,ny;
    int min,newg,step=0;

    printf("Enter 6 x 6 warehouse grid:\n");

    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            scanf("%d",&grid[i][j]);

    printf("Enter starting position: ");
    scanf("%d%d",&sx,&sy);

    printf("Enter goal position: ");
    scanf("%d%d",&gx,&gy);

    if(!valid(sx,sy) || !valid(gx,gy))
    {
        printf("Invalid start or goal!");
        return 0;
    }

    /* Initialize cells */
    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            g[i][j]=INF;
            h[i][j]=heuristic(i,j);

            open[i][j]=0;
            closed[i][j]=0;

            px[i][j]=-1;
            py[i][j]=-1;
        }
    }

    /* Add start to OPEN */
    g[sx][sy]=0;
    open[sx][sy]=1;

    while(1)
    {
        min=INF;
        x=-1;
        y=-1;

        /* Select minimum f value */
        for(i=0;i<N;i++)
        {
            for(j=0;j<N;j++)
            {
                if(open[i][j] &&
                   g[i][j]+h[i][j]<min)
                {
                    min=g[i][j]+h[i][j];
                    x=i;
                    y=j;
                }
            }
        }

        if(x==-1)
        {
            printf("\nNo path found!");
            return 0;
        }

        /* Move from OPEN to CLOSED */
        open[x][y]=0;
        closed[x][y]=1;

        printf("\nIteration %d: (%d,%d)\n",
               ++step,x,y);

        /* Check goal */
        if(x==gx && y==gy)
        {
            show();
            break;
        }

        /* Explore neighboring cells */
        for(k=0;k<4;k++)
        {
            nx=x+dx[k];
            ny=y+dy[k];

            if(valid(nx,ny) && !closed[nx][ny])
            {
                newg=g[x][y]+1;

                if(newg<g[nx][ny])
                {
                    g[nx][ny]=newg;

                    px[nx][ny]=x;
                    py[nx][ny]=y;

                    open[nx][ny]=1;
                }
            }
        }

        show();
    }

    printf("\nOPTIMAL PATH:\n");

    printpath(gx,gy);

    printf("\nTotal path cost: %d",g[gx][gy]);

    printf("\n\nOPTIMIZED GRID:\n");

    for(i=0;i<N;i++)
    {
        for(j=0;j<N;j++)
        {
            if(i==sx && j==sy)
                printf("S ");

            else if(i==gx && j==gy)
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

    return 0;
}

#include <stdio.h>

char b[4][4];
int d[4][2]={{0,1},{1,0},{1,1},{1,-1}};

int win(char p)
{
    int i,j,k,r,c;
    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            for(k=0;k<4;k++)
            {
                r=i+2*d[k][0];
                c=j+2*d[k][1];
                if(r>=0 && r<4 && c>=0 && c<4 &&
                   b[i][j]==p && b[r][c]==p &&
                   b[i+d[k][0]][j+d[k][1]]==p)
                    return 1;
            }
    return 0;
}

int drop(int c,char p)
{
    int r;
    for(r=3;r>=0;r--)
        if(b[r][c]=='.')
        {
            b[r][c]=p;
            return r;
        }
    return -1;
}

int minimax(int max,int a,int z)
{
    int c,r,v,best;
    if(win('X')) return 10;
    if(win('O')) return -10;

    best=max?-100:100;

    for(c=0;c<4;c++)
    {
        r=drop(c,max?'X':'O');
        if(r==-1) continue;

        v=minimax(!max,a,z);
        b[r][c]='.';

        if(max)
        {
            if(v>best) best=v;
            if(best>a) a=best;
        }
        else
        {
            if(v<best) best=v;
            if(best<z) z=best;
        }
        if(a>=z) break;
    }
    return (best==100 || best==-100)?0:best;
}

void display()
{
    int i,j;
    printf("\n1 2 3 4\n");
    for(i=0;i<4;i++)
    {
        for(j=0;j<4;j++)
            printf("%c ",b[i][j]);
        printf("\n");
    }
}

int main()
{
    int i,j,c,r,v,best,col,t;

    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            b[i][j]='.';

    for(t=0;t<16;t++)
    {
        if(t%2==0)
        {
            best=-100;
            for(c=0;c<4;c++)
            {
                r=drop(c,'X');
                if(r==-1) continue;
                v=minimax(0,-100,100);
                b[r][c]='.';
                if(v>best)
                {
                    best=v;
                    col=c;
                }
            }
            drop(col,'X');
            printf("\nAI chooses column %d\n",col+1);
        }
        else
        {
            do
            {
                printf("\nEnter column (1-4): ");
                scanf("%d",&c);
            }while(c<1 || c>4 || drop(c-1,'O')==-1);
        }

        display();

        if(win('X') || win('O'))
        {
            printf("\n%c Wins!",win('X')?'X':'O');
            return 0;
        }
    }
    printf("\nGame Draw!");
    return 0;
}
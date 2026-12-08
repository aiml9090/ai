#include <stdio.h>

char b[9]={'-','-','-','-','-','-','-','-','-'};

int w[8][3]={
    {0,1,2},{3,4,5},{6,7,8},
    {0,3,6},{1,4,7},{2,5,8},
    {0,4,8},{2,4,6}
};

void show()
{
    int i;
    for(i=0;i<9;i++)
    {
        printf("%c ",b[i]);
        if(i%3==2) printf("\n");
    }
}

int win(char p)
{
    int i;
    for(i=0;i<8;i++)
        if(b[w[i][0]]==p &&
           b[w[i][1]]==p &&
           b[w[i][2]]==p)
            return 1;
    return 0;
}

int full()
{
    int i;
    for(i=0;i<9;i++)
        if(b[i]=='-') return 0;
    return 1;
}

int minimax(int max)
{
    int i,v,best;

    if(win('X')) return 10;
    if(win('O')) return -10;
    if(full()) return 0;

    best=max ? -100 : 100;

    for(i=0;i<9;i++)
    {
        if(b[i]=='-')
        {
            b[i]=max ? 'X' : 'O';
            v=minimax(!max);
            b[i]='-';

            if(max && v>best) best=v;
            if(!max && v<best) best=v;
        }
    }
    return best;
}

void ai()
{
    int i,v,best=-100,pos=-1;

    for(i=0;i<9;i++)
    {
        if(b[i]=='-')
        {
            b[i]='X';
            v=minimax(0);
            b[i]='-';

            if(v>best)
            {
                best=v;
                pos=i;
            }
        }
    }

    if(pos!=-1)
    {
        b[pos]='X';
        printf("AI selects: %d\n",pos+1);
    }
}

int main()
{
    int p;

    printf("TIC TAC TOE USING MINIMAX\n");
    printf("Human: O, AI: X\n");
    printf("Enter position from 1 to 9\n");

    show();

    while(1)
    {
        printf("\nEnter your move: ");
        scanf("%d",&p);

        if(p<1 || p>9 || b[p-1]!='-')
        {
            printf("Invalid move!\n");
            continue;
        }

        b[p-1]='O';
        show();

        if(win('O') || full()) break;

        ai();
        show();

        if(win('X') || full()) break;
    }

    if(win('X'))
        printf("\nAI Wins!");
    else if(win('O'))
        printf("\nHuman Wins!");
    else
        printf("\nMatch Draw!");

    return 0;
}
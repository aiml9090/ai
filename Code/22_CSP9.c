#include <stdio.h>
#include <stdlib.h>

int n,queen[20];

/* Check constraints */
int safe(int r,int c)
{
    int i;

    for(i=0;i<r;i++)
    {
        /* Same column */
        if(queen[i]==c)
            return 0;

        /* Same diagonal */
        if(abs(queen[i]-c)==abs(i-r))
            return 0;
    }

    return 1;
}

/* Backtracking algorithm */
int solve(int r)
{
    int c;

    if(r==n)
        return 1;

    for(c=0;c<n;c++)
    {
        if(safe(r,c))
        {
            queen[r]=c;

            if(solve(r+1))
                return 1;

            queen[r]=-1;
        }
    }

    return 0;
}

int main(void)
{
    int i,j;

    printf("N-QUEENS USING CSP\n");

    printf("Enter number of queens: ");
    scanf("%d",&n);

    if(n<1 || n>20)
    {
        printf("Enter N between 1 and 20");
        return 0;
    }

    for(i=0;i<n;i++)
        queen[i]=-1;

    if(solve(0))
    {
        printf("\nFINAL CHESSBOARD:\n");

        for(i=0;i<n;i++)
        {
            for(j=0;j<n;j++)
            {
                if(queen[i]==j)
                    printf("Q ");
                else
                    printf(". ");
            }

            printf("\n");
        }

        printf("\nAll constraints satisfied!");
    }
    else
        printf("\nNo solution possible!");

    return 0;
}
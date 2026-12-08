#include <stdio.h>

#define N 6
#define M 5

int strength[N],capacity[M];
int room[N];

/* Check constraints */
int safe(int c,int r)
{
    int i;

    if(strength[c]>capacity[r])
        return 0;

    for(i=0;i<c;i++)
        if(room[i]==r)
            return 0;

    return 1;
}

/* Backtracking algorithm */
int solve(int c)
{
    int r;

    if(c==N)
        return 1;

    for(r=0;r<M;r++)
    {
        if(safe(c,r))
        {
            room[c]=r;

            if(solve(c+1))
                return 1;

            room[c]=-1;
        }
    }

    return 0;
}

int main(void)
{
    int i;

    printf("CLASSROOM ALLOCATION USING CSP\n");

    printf("Enter capacities of 5 classrooms:\n");
    for(i=0;i<M;i++)
        scanf("%d",&capacity[i]);

    printf("Enter strengths of 6 courses:\n");
    for(i=0;i<N;i++)
        scanf("%d",&strength[i]);

    for(i=0;i<N;i++)
        room[i]=-1;

    if(solve(0))
    {
        printf("\nFINAL CLASSROOM ALLOCATION\n");
        printf("Course\tStrength\tRoom\tCapacity\n");

        for(i=0;i<N;i++)
            printf("C%d\t%d\t\tR%d\t%d\n",
                   i+1,strength[i],room[i]+1,
                   capacity[room[i]]);

        printf("\nAll constraints satisfied!");
    }
    else
        printf("\nNo valid classroom allocation possible!");

    return 0;
}
#include <stdio.h>

#define N 5
#define T 4
#define R 3

char *course[N]={"AI","CN","DBMS","OS","ML"};

/* Faculty: A=0, B=1, C=2 */
int faculty[N]={0,1,0,2,1};

/* Student groups */
int group[N]={1,1,2,2,3};

int slot[N],room[N];

/* Check whether assignment is valid */
int safe(int x,int t,int r)
{
    int i;

    for(i=0;i<x;i++)
    {
        if(slot[i]==t)
        {
            /* Faculty conflict */
            if(faculty[i]==faculty[x])
                return 0;

            /* Student group conflict */
            if(group[i]==group[x])
                return 0;

            /* Classroom conflict */
            if(room[i]==r)
                return 0;
        }
    }

    return 1;
}

/* Backtracking Search */
int solve(int x)
{
    int t,r;

    /* All courses assigned */
    if(x==N)
        return 1;

    for(t=0;t<T;t++)
    {
        for(r=0;r<R;r++)
        {
            if(safe(x,t,r))
            {
                /* Assign time slot and classroom */
                slot[x]=t;
                room[x]=r;

                /* Schedule next course */
                if(solve(x+1))
                    return 1;

                /* Backtrack */
                slot[x]=-1;
                room[x]=-1;
            }
        }
    }

    return 0;
}

int main(void)
{
    int i;

    /* Initialize assignments */
    for(i=0;i<N;i++)
    {
        slot[i]=-1;
        room[i]=-1;
    }

    printf("COLLEGE TIMETABLE GENERATION\n");

    if(solve(0))
    {
        printf("\nVALID TIMETABLE\n");

        printf("Course\tFaculty\tGroup\tSlot\tRoom\n");

        for(i=0;i<N;i++)
        {
            printf("%s\t%c\t%d\t%d\t%d\n",
                   course[i],
                   'A'+faculty[i],
                   group[i],
                   slot[i]+1,
                   room[i]+1);
        }

        printf("\nAll constraints satisfied!");
    }
    else
    {
        printf("\nNo valid timetable possible!");
    }

    return 0;
}
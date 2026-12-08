#include <stdio.h>
#include <stdlib.h>

#define N 10
#define P 20
#define G 100
#define T 15

int pop[P][N],next[P][N],best[N];
int conflict[N][N];
int bp=32767;

/* Calculate penalty */
int penalty(int a[])
{
    int i,j,s=0;
    int day[5]={0};

    /* Examination conflicts */
    for(i=0;i<N;i++)
        for(j=i+1;j<N;j++)
            if(conflict[i][j] && a[i]==a[j])
                s+=100;

    /* Count exams on each day */
    for(i=0;i<N;i++)
        day[a[i]/3]++;

    /* Distribution penalty */
    for(i=0;i<5;i++)
        s+=abs(day[i]-2);

    return s;
}

/* Tournament selection */
int selectp(void)
{
    int a=rand()%P,b=rand()%P;

    return penalty(pop[a])<penalty(pop[b])?a:b;
}

/* Single-point crossover */
void cross(int a[],int b[],int c[])
{
    int i,k=rand()%(N-1)+1;

    for(i=0;i<N;i++)
    {
        if(i<k)
            c[i]=a[i];
        else
            c[i]=b[i];
    }
}

int main(void)
{
    int i,j,g,a,b,f;

    srand(1);

    printf("Enter conflict matrix (10x10):\n");

    for(i=0;i<N;i++)
        for(j=0;j<N;j++)
            scanf("%d",&conflict[i][j]);

    /* Generate random population */
    for(i=0;i<P;i++)
        for(j=0;j<N;j++)
            pop[i][j]=rand()%T;

    printf("\nGeneration Penalty Fitness\n");

    for(g=0;g<=G;g++)
    {
        /* Find best chromosome */
        for(i=0;i<P;i++)
        {
            f=penalty(pop[i]);

            if(f<bp)
            {
                bp=f;

                for(j=0;j<N;j++)
                    best[j]=pop[i][j];
            }
        }

        if(g%10==0)
            printf("%d\t%d\t%.4f\n",
                   g,bp,1.0/(1.0+bp));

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
                next[i][rand()%N]=rand()%T;
        }

        /* Replace old population */
        for(i=0;i<P;i++)
            for(j=0;j<N;j++)
                pop[i][j]=next[i][j];
    }

    printf("\nOPTIMIZED EXAM TIMETABLE\n");

    for(i=0;i<N;i++)
        printf("Subject %d: Day %d, Slot %d\n",
               i+1,best[i]/3+1,best[i]%3+1);

    printf("\nTotal conflicts: %d",bp/100);
    printf("\nMinimum penalty found: %d",bp);
    printf("\nBest fitness: %.4f",1.0/(1.0+bp));

    if(bp/100==0)
        printf("\nConflict-free timetable!");

    return 0;
}
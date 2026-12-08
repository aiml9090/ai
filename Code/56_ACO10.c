#include <stdio.h>
#include <stdlib.h>

#define N 256
#define A 20
#define G 100
#define MAX 20

int img[MAX][MAX],seg[MAX][MAX];
int hist[N],rows,cols;

int ant[A][2],best[2];

double ph[N],fit[A];
double bf=-1;

/* Random number between 0 and 1 */
double rnd(void)
{
    return rand()/(RAND_MAX+1.0);
}

/* Select threshold using pheromone */
int selectthreshold(int exclude)
{
    int j,b=1;
    double sum=0,r;

    for(j=1;j<N;j++)
    {
        if(j!=exclude)
        {
            sum+=ph[j];
            b=j;
        }
    }

    r=rnd()*sum;

    for(j=1;j<N;j++)
    {
        if(j!=exclude)
        {
            r-=ph[j];

            if(r<0)
                return j;
        }
    }

    return b;
}

/* Otsu fitness function */
double fitness(int a[])
{
    int i,k;
    double w[3]={0},s[3]={0};
    double mean=0,f=0,m;
    double total=rows*cols;

    for(i=0;i<N;i++)
    {
        if(i<a[0])
            k=0;
        else if(i<a[1])
            k=1;
        else
            k=2;

        w[k]+=hist[i];
        s[k]+=(double)i*hist[i];

        mean+=(double)i*hist[i];
    }

    mean/=total;

    for(k=0;k<3;k++)
    {
        if(w[k]==0)
            return 0;

        m=s[k]/w[k];

        f+=(w[k]/total)*(m-mean)*(m-mean);
    }

    return f;
}

/* Display image matrix */
void display(int a[MAX][MAX])
{
    int i,j;

    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
            printf("%4d",a[i][j]);

        printf("\n");
    }
}

/* Save image in PGM format */
void saveimage(char *name,int a[MAX][MAX])
{
    int i,j;
    FILE *fp;

    fp=fopen(name,"w");

    if(fp==NULL)
        return;

    fprintf(fp,"P2\n%d %d\n255\n",cols,rows);

    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
            fprintf(fp,"%d ",a[i][j]);

        fprintf(fp,"\n");
    }

    fclose(fp);
}

int main(void)
{
    int i,j,k,a,t;
    int initial[2];
    double q,old;

    srand(1);

    printf("Enter image rows and columns: ");
    scanf("%d%d",&rows,&cols);

    if(rows<1 || rows>MAX ||
       cols<1 || cols>MAX)
    {
        printf("Invalid image size!");
        return 0;
    }

    printf("Enter pixel intensities:\n");

    /* Input image and construct histogram */
    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
        {
            scanf("%d",&img[i][j]);

            if(img[i][j]<0 || img[i][j]>255)
            {
                printf("Invalid pixel intensity!");
                return 0;
            }

            hist[img[i][j]]++;
        }
    }

    printf("Enter two initial thresholds: ");
    scanf("%d%d",&initial[0],&initial[1]);

    if(initial[0]<1 || initial[1]>255 ||
       initial[0]>=initial[1])
    {
        printf("Invalid thresholds!");
        return 0;
    }

    old=fitness(initial);

    /* Initialize pheromone */
    for(j=1;j<N;j++)
        ph[j]=1.0;

    printf("\nIteration Best Fitness\n");

    for(k=1;k<=G;k++)
    {
        /* Construct threshold combinations */
        for(a=0;a<A;a++)
        {
            ant[a][0]=selectthreshold(-1);

            ant[a][1]=selectthreshold(ant[a][0]);

            /* Arrange thresholds in ascending order */
            if(ant[a][0]>ant[a][1])
            {
                t=ant[a][0];
                ant[a][0]=ant[a][1];
                ant[a][1]=t;
            }

            /* Calculate segmentation quality */
            fit[a]=fitness(ant[a]);

            /* Update best thresholds */
            if(fit[a]>bf)
            {
                bf=fit[a];

                best[0]=ant[a][0];
                best[1]=ant[a][1];
            }
        }

        /* Pheromone evaporation */
        for(j=1;j<N;j++)
            ph[j]*=0.5;

        /* Pheromone deposition */
        for(a=0;a<A;a++)
        {
            q=fit[a]/10000.0;

            ph[ant[a][0]]+=q;
            ph[ant[a][1]]+=q;
        }

        if(k==1 || k%10==0)
            printf("%d\t%.2f\n",k,bf);
    }

    if(bf<=0)
    {
        printf("\nNo valid three-region segmentation found!");
        return 0;
    }

    /* Generate segmented image */
    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
        {
            if(img[i][j]<best[0])
                seg[i][j]=0;

            else if(img[i][j]<best[1])
                seg[i][j]=128;

            else
                seg[i][j]=255;
        }
    }

    printf("\nOPTIMIZED THRESHOLDS\n");

    printf("T1 = %d\n",best[0]);
    printf("T2 = %d\n",best[1]);

    printf("\nORIGINAL IMAGE\n");
    display(img);

    printf("\nSEGMENTED IMAGE\n");
    display(seg);

    printf("\nSEGMENTATION COMPARISON\n");

    printf("Initial fitness: %.2f\n",old);
    printf("Optimized fitness: %.2f\n",bf);

    if(old>0)
        printf("Improvement: %.2f%%\n",
               100.0*(bf-old)/old);

    /* Save original and segmented images */
    saveimage("ORIG.PGM",img);
    saveimage("SEG.PGM",seg);

    return 0;
}
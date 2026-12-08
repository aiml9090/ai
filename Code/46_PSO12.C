#include <stdio.h>
#include <stdlib.h>

#define N 2
#define P 20
#define G 100
#define MAX 20

int img[MAX][MAX],seg[MAX][MAX];
int rows,cols;

double x[P][N],v[P][N];
double pb[P][N],gb[N];
double pf[P],gf=-1;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Maintain valid threshold values */
void repair(double a[])
{
    double t;

    if(a[0]>a[1])
    {
        t=a[0];
        a[0]=a[1];
        a[1]=t;
    }

    if(a[0]<1)
        a[0]=1;

    if(a[0]>254)
        a[0]=254;

    if(a[1]<a[0]+1)
        a[1]=a[0]+1;

    if(a[1]>255)
        a[1]=255;
}

/* Calculate Otsu's between-class variance */
double fitness(double a[])
{
    int i,j,k,p,t1,t2;
    int count[3]={0};

    double sum[3]={0};
    double mean,total=0,f=0,m,w;

    t1=(int)a[0];
    t2=(int)a[1];

    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
        {
            p=img[i][j];

            if(p<t1)
                k=0;
            else if(p<t2)
                k=1;
            else
                k=2;

            count[k]++;
            sum[k]+=p;
            total+=p;
        }
    }

    mean=total/(rows*cols);

    for(k=0;k<3;k++)
    {
        if(count[k]==0)
            return -1;

        w=(double)count[k]/(rows*cols);
        m=sum[k]/count[k];

        f+=w*(m-mean)*(m-mean);
    }

    return f;
}

/* Display image matrix */
void show(int a[MAX][MAX])
{
    int i,j;

    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
            printf("%4d",a[i][j]);

        printf("\n");
    }
}

/* Save grayscale image in PGM format */
void save(char *name,int a[MAX][MAX])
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
    int i,j,k,t1,t2;
    double f,r1,r2;

    srand(1);

    printf("Enter image rows and columns:\n");
    scanf("%d%d",&rows,&cols);

    if(rows<1 || rows>MAX || cols<1 || cols>MAX)
    {
        printf("Invalid image size!");
        return 0;
    }

    printf("Enter pixel intensities:\n");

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
        }
    }

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        for(j=0;j<N;j++)
        {
            x[i][j]=1+rnd()*254;
            v[i][j]=rnd()*10-5;
        }

        if(i==0)
        {
            x[i][0]=80;
            x[i][1]=160;
        }

        repair(x[i]);

        pf[i]=-2;
    }

    printf("\nIteration Fitness\n");

    for(k=0;k<=G;k++)
    {
        /* Evaluate particles */
        for(i=0;i<P;i++)
        {
            f=fitness(x[i]);

            /* Update personal best */
            if(f>pf[i])
            {
                pf[i]=f;

                for(j=0;j<N;j++)
                    pb[i][j]=x[i][j];
            }

            /* Update global best */
            if(f>gf)
            {
                gf=f;

                for(j=0;j<N;j++)
                    gb[j]=x[i][j];
            }
        }

        if(k%10==0)
            printf("%d\t%.2f\n",k,gf);

        if(k==G)
            break;

        /* Update velocity and position */
        for(i=0;i<P;i++)
        {
            for(j=0;j<N;j++)
            {
                r1=rnd();
                r2=rnd();

                v[i][j]=0.7*v[i][j]
                +1.5*r1*(pb[i][j]-x[i][j])
                +1.5*r2*(gb[j]-x[i][j]);

                x[i][j]+=v[i][j];
            }

            repair(x[i]);
        }
    }

    if(gf<0)
    {
        printf("\nNo valid three-region segmentation found!");
        return 0;
    }

    t1=(int)gb[0];
    t2=(int)gb[1];

    /* Generate segmented image */
    for(i=0;i<rows;i++)
    {
        for(j=0;j<cols;j++)
        {
            if(img[i][j]<t1)
                seg[i][j]=0;

            else if(img[i][j]<t2)
                seg[i][j]=128;

            else
                seg[i][j]=255;
        }
    }

    printf("\nORIGINAL IMAGE\n");
    show(img);

    printf("\nSEGMENTED IMAGE\n");
    show(seg);

    printf("\nOptimal Threshold 1: %d",t1);
    printf("\nOptimal Threshold 2: %d",t2);

    printf("\nMaximum variance found: %.2f",gf);

    save("ORIGINAL.PGM",img);
    save("SEGMENT.PGM",seg);

    return 0;
}
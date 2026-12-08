#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define P 20
#define G 100
#define MIN 0
#define MAX 90
#define PI 3.141592653589793

double x[P],v[P];
double pb[P],gb;
double pf[P],gf=-1;

double sunlight,area,eff,hours,sun;

/* Random number between 0 and 1 */
double rnd(void)
{
    return (double)rand()/RAND_MAX;
}

/* Calculate estimated solar energy */
double fitness(double a)
{
    double c;

    c=cos((a-sun)*PI/180.0);

    if(c<0)
        c=0;

    return sunlight*area*eff*hours*c/1000.0;
}

int main(void)
{
    int i,k;
    double f,r1,r2,initial,old;

    srand(1);

    printf("Enter solar irradiance (W/m2): ");
    scanf("%lf",&sunlight);

    printf("Enter panel area (m2): ");
    scanf("%lf",&area);

    printf("Enter efficiency percentage: ");
    scanf("%lf",&eff);

    printf("Enter sunlight duration (hours): ");
    scanf("%lf",&hours);

    printf("Enter solar zenith angle: ");
    scanf("%lf",&sun);

    printf("Enter initial tilt angle: ");
    scanf("%lf",&initial);

    if(initial<MIN || initial>MAX ||
       sun<0 || sun>90 || sunlight<0 ||
       area<=0 || eff<=0 || eff>100 || hours<=0)
    {
        printf("Invalid input!");
        return 0;
    }

    eff=eff/100.0;

    old=fitness(initial);

    /* Initialize particles */
    for(i=0;i<P;i++)
    {
        x[i]=MIN+rnd()*(MAX-MIN);
        v[i]=rnd()*10-5;

        if(i==0)
            x[i]=initial;

        pf[i]=-1;
    }

    printf("\nIteration Energy\n");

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
                pb[i]=x[i];
            }

            /* Update global best */
            if(f>gf)
            {
                gf=f;
                gb=x[i];
            }
        }

        if(k%10==0)
            printf("%d\t%.6f\n",k,gf);

        if(k==G)
            break;

        /* Update velocity and position */
        for(i=0;i<P;i++)
        {
            r1=rnd();
            r2=rnd();

            v[i]=0.7*v[i]
            +1.5*r1*(pb[i]-x[i])
            +1.5*r2*(gb-x[i]);

            x[i]+=v[i];

            /* Tilt angle constraints */
            if(x[i]<MIN)
                x[i]=MIN;

            if(x[i]>MAX)
                x[i]=MAX;
        }
    }

    printf("\nSOLAR PANEL OPTIMIZATION\n");

    printf("\nInitial angle: %.2f degrees",initial);

    printf("\nOptimal angle: %.2f degrees",gb);

    printf("\nInitial energy: %.2f kWh",old);

    printf("\nMaximum energy: %.2f kWh",gf);

    printf("\nAdditional energy: %.2f kWh",gf-old);

    return 0;
}
#include <stdio.h>

char *fact[] = {"VENUE_BOOKED", "SPEAKER_CONFIRMED", "INVITES_SENT",
                "EQUIPMENT_READY", "EVENT_READY"};
/* operator i achieves fact i */
char *opn[]  = {"Venue_Booking", "Speaker_Confirmation", "Invitation_Distribution",
                "Equipment_Installation", "Final_Preparation", "FINISH"};
int pre[5][3] = { {-1,-1,-1}, {0,-1,-1}, {0,1,-1}, {0,-1,-1}, {1,2,3} };

int in[6];              /* step is in the plan */
int ord[6][6];          /* ord[a][b]=1 : a must come before b */
int ag[50][2], na = 0;  /* agenda of open preconditions: (consumer, fact) */

void add(int p)         /* add step p and its open preconditions */
{
    int i;
    in[p] = 1;
    printf("  ADD STEP %s\n", opn[p]);
    for (i = 0; i < 3; i++)
        if (pre[p][i] >= 0) { ag[na][0] = p; ag[na][1] = pre[p][i]; na++; }
}

int main(void)
{
    int k, c, p, i, j, cnt = 0, round = 0, left, done[6], pick[6];

    printf("SYMPOSIUM ORGANIZATION - PARTIAL ORDER PLANNING\n");
    printf("Start: no tasks done      Finish needs: EVENT_READY\n\n");

    ag[na][0] = 5; ag[na][1] = 4; na++;     /* FINISH needs EVENT_READY */

    for (k = 0; k < na; k++) {              /* agenda grows while we loop */
        c = ag[k][0]; p = ag[k][1];
        printf("Open precondition: %s needs %s\n", opn[c], fact[p]);
        if (!in[p]) add(p);
        else printf("  Step %s already in plan (reuse)\n", opn[p]);
        ord[p][c] = 1;
        printf("  CAUSAL LINK: %s --%s--> %s\n", opn[p], fact[p], opn[c]);
        printf("  ORDER: %s < %s\n", opn[p], opn[c]);
    }
    printf("\nThreats: none (no activity undoes another's effect)\n");

    printf("\n==============================\n");
    printf("PARTIAL ORDER (parallel levels)\n");
    printf("==============================\n");
    for (i = 0; i < 5; i++) { done[i] = 0; cnt += in[i]; }
    for (left = cnt; left > 0; ) {
        int m = 0;
        for (i = 0; i < 5; i++) {
            int ready = in[i] && !done[i];
            for (j = 0; j < 5 && ready; j++)
                if (in[j] && ord[j][i] && !done[j]) ready = 0;
            if (ready) pick[m++] = i;
        }
        printf("Level %d: ", ++round);
        for (i = 0; i < m; i++) {
            printf("%s%s", opn[pick[i]], i < m - 1 ? "  ||  " : "");
            done[pick[i]] = 1;
        }
        printf("\n");
        left -= m;
    }

    printf("\n==============================\n");
    printf("ONE VALID EXECUTION PLAN\n");
    printf("==============================\n");
    for (i = 0, k = 1; i < 5; i++) ;
    k = 1;
    for (j = 0; j < 5; j++) done[j] = 0;
    for (left = cnt; left > 0; ) {
        for (i = 0; i < 5; i++) {
            int ready = in[i] && !done[i];
            for (j = 0; j < 5 && ready; j++)
                if (in[j] && ord[j][i] && !done[j]) ready = 0;
            if (ready) {
                printf("%d. %s\n", k++, opn[i]);
                done[i] = 1; left--;
                break;
            }
        }
    }
    printf("\nGOAL ACHIEVED: Symposium is ready\n");
    return 0;
}
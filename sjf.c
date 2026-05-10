#include <stdio.h>
#define MAX 10

int main() {
    int n, i, j, min_bt, sel;
    int pid[MAX], at[MAX], bt[MAX], ct[MAX];
    int tat[MAX], wt[MAX], done[MAX];
    float twt=0, ttat=0;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    for (i=0; i<n; i++) {
        printf("PID Arrival Burst for P%d: ", i+1);
        scanf("%d %d %d", &pid[i], &at[i], &bt[i]);
        done[i] = 0;
    }

    int time=0, completed=0;
    while (completed < n) {
        min_bt = 9999; sel = -1;
        for (i=0; i<n; i++)
            if (!done[i] && at[i]<=time && bt[i]<min_bt) {
                min_bt = bt[i]; sel = i;
            }
        if (sel == -1) { time++; continue; }
        time += bt[sel];
        ct[sel]  = time;
        tat[sel] = ct[sel] - at[sel];
        wt[sel]  = tat[sel] - bt[sel];
        done[sel]= 1; completed++;
        twt += wt[sel]; ttat += tat[sel];
    }

    printf("\n%-5s %-5s %-5s %-5s %-5s %-5s\n",
           "PID","AT","BT","CT","TAT","WT");
    for (i=0; i<n; i++)
        printf("P%-4d %-5d %-5d %-5d %-5d %-5d\n",
               pid[i],at[i],bt[i],ct[i],tat[i],wt[i]);
    printf("\nAvg WT=%.2f  Avg TAT=%.2f\n", twt/n, ttat/n);
    return 0;
}

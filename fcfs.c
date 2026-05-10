#include <stdio.h>

int main() {
    int n, i, j;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], at[n], bt[n], ct[n], tat[n], wt[n], st[n];

    for (i = 0; i < n; i++) {
        printf("Enter PID, Arrival Time, Burst Time for P%d: ", i+1);
        scanf("%d %d %d", &pid[i], &at[i], &bt[i]);
    }

    // Sort by Arrival Time (Bubble Sort)
    for (i = 0; i < n-1; i++)
        for (j = 0; j < n-i-1; j++)
            if (at[j] > at[j+1]) {
                int tmp;
                tmp=pid[j]; pid[j]=pid[j+1]; pid[j+1]=tmp;
                tmp=at[j];  at[j]=at[j+1];   at[j+1]=tmp;
                tmp=bt[j];  bt[j]=bt[j+1];   bt[j+1]=tmp;
            }

    int time = 0;
    float total_wt = 0, total_tat = 0;

    for (i = 0; i < n; i++) {
        if (time < at[i]) time = at[i];
        st[i]  = time;
        ct[i]  = st[i] + bt[i];
        tat[i] = ct[i] - at[i];
        wt[i]  = tat[i] - bt[i];
        time   = ct[i];
        total_wt  += wt[i];
        total_tat += tat[i];
    }

    // Gantt Chart
    printf("\nGantt Chart:\n|");
    for (i = 0; i < n; i++) printf(" P%d |", pid[i]);
    printf("\n%d", st[0]);
    for (i = 0; i < n; i++) printf("    %d", ct[i]);

    printf("\n\n%-5s %-5s %-5s %-5s %-5s %-5s\n",
           "PID","AT","BT","CT","TAT","WT");
    for (i = 0; i < n; i++)
        printf("P%-4d %-5d %-5d %-5d %-5d %-5d\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage Waiting Time    = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);
    return 0;
}

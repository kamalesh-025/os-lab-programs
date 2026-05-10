#include <stdio.h>
#define MAX 10

int main() {
    int n, i, sel, min_pri;
    int pid[MAX],at[MAX],bt[MAX],pri[MAX];
    int ct[MAX],tat[MAX],wt[MAX],done[MAX];
    float twt=0, ttat=0;

    printf("Enter number of processes: "); scanf("%d",&n);
    for (i=0;i<n;i++) {
        printf("PID AT BT Priority for P%d: ",i+1);
        scanf("%d%d%d%d",&pid[i],&at[i],&bt[i],&pri[i]);
        done[i]=0;
    }

    int time=0, completed=0;
    while (completed<n) {
        min_pri=9999; sel=-1;
        for (i=0;i<n;i++)
            if (!done[i] && at[i]<=time && pri[i]<min_pri) {
                min_pri=pri[i]; sel=i;
            }
        if (sel==-1) { time++; continue; }
        time += bt[sel];
        ct[sel]=time;
        tat[sel]=ct[sel]-at[sel];
        wt[sel]=tat[sel]-bt[sel];
        done[sel]=1; completed++;
        twt+=wt[sel]; ttat+=tat[sel];
    }

    printf("\n%-4s %-4s %-4s %-4s %-4s %-4s %-4s\n",
           "PID","AT","BT","PRI","CT","TAT","WT");
    for (i=0;i<n;i++)
        printf("P%-3d %-4d %-4d %-4d %-4d %-4d %-4d\n",
               pid[i],at[i],bt[i],pri[i],ct[i],tat[i],wt[i]);
    printf("\nAvg WT=%.2f  Avg TAT=%.2f\n",twt/n,ttat/n);
    return 0;
}

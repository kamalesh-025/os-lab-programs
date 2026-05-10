#include <stdio.h>
#define MAX 10

int main() {
    int n, tq, i;
    int pid[MAX],at[MAX],bt[MAX],rem[MAX];
    int ct[MAX],tat[MAX],wt[MAX];
    float twt=0,ttat=0;

    printf("Enter processes and Time Quantum: ");
    printf("\nNumber of processes: "); scanf("%d",&n);
    for (i=0;i<n;i++) {
        printf("PID AT BT for P%d: ",i+1);
        scanf("%d %d %d",&pid[i],&at[i],&bt[i]);
        rem[i]=bt[i];
    }
    printf("Time Quantum: "); scanf("%d",&tq);

    int time=0, done=0;
    int queue[100], front=0, rear=0, inQ[MAX]={0};

    // Add first arrived process
    for (i=0;i<n;i++) if(at[i]==0){queue[rear++]=i;inQ[i]=1;}

    while (done < n) {
        if (front==rear) { time++; continue; }
        int cur = queue[front++];
        int exec = (rem[cur]<tq) ? rem[cur] : tq;
        rem[cur] -= exec;
        time += exec;
        // Enqueue newly arrived
        for (i=0;i<n;i++)
            if (!inQ[i] && at[i]<=time) {queue[rear++]=i;inQ[i]=1;}
        if (rem[cur]>0) queue[rear++]=cur;
        else { ct[cur]=time; done++; }
    }

    printf("\n%-4s %-4s %-4s %-4s %-4s %-4s\n",
           "PID","AT","BT","CT","TAT","WT");
    for (i=0;i<n;i++) {
        tat[i]=ct[i]-at[i]; wt[i]=tat[i]-bt[i];
        twt+=wt[i]; ttat+=tat[i];
        printf("P%-3d %-4d %-4d %-4d %-4d %-4d\n",
               pid[i],at[i],bt[i],ct[i],tat[i],wt[i]);
    }
    printf("\nAvg WT=%.2f  Avg TAT=%.2f\n",twt/n,ttat/n);
    return 0;
}

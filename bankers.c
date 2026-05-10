#include <stdio.h>
#define MAX 10

int main() {
    int n, m, i, j, k, found;
    int alloc[MAX][MAX], maxi[MAX][MAX];
    int need[MAX][MAX], avail[MAX];
    int finish[MAX]={0}, safeSeq[MAX], work[MAX];

    printf("Processes and Resources: "); scanf("%d %d",&n,&m);

    printf("Allocation matrix:\n");
    for (i=0;i<n;i++) for(j=0;j<m;j++) scanf("%d",&alloc[i][j]);

    printf("Max matrix:\n");
    for (i=0;i<n;i++) for(j=0;j<m;j++) scanf("%d",&maxi[i][j]);

    printf("Available resources:\n");
    for (j=0;j<m;j++) { scanf("%d",&avail[j]); work[j]=avail[j]; }

    // Compute Need
    printf("\nNeed Matrix:\n");
    for (i=0;i<n;i++) {
        for(j=0;j<m;j++) {
            need[i][j]=maxi[i][j]-alloc[i][j];
            printf("%d ",need[i][j]);
        }
        printf("\n");
    }

    int count=0;
    while (count<n) {
        found=0;
        for (i=0;i<n;i++) {
            if (!finish[i]) {
                int ok=1;
                for(j=0;j<m;j++) if(need[i][j]>work[j]){ok=0;break;}
                if (ok) {
                    for(j=0;j<m;j++) work[j]+=alloc[i][j];
                    finish[i]=1; safeSeq[count++]=i; found=1;
                }
            }
        }
        if (!found) break;
    }

    if (count==n) {
        printf("\nSafe Sequence: ");
        for (i=0;i<n;i++) printf("P%d ",safeSeq[i]);
        printf("\nSystem is in SAFE state.\n");
    } else printf("System is in UNSAFE state!\n");
    return 0;
}

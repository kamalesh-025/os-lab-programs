#include <stdio.h>
#define MAX 10

int main() {
    int n, m, i, j, found;
    int alloc[MAX][MAX], req[MAX][MAX], avail[MAX], work[MAX];
    int finish[MAX];

    printf("Processes and Resources: "); scanf("%d %d",&n,&m);

    printf("Allocation matrix:\n");
    for (i=0;i<n;i++) for(j=0;j<m;j++) scanf("%d",&alloc[i][j]);

    printf("Request matrix:\n");
    for (i=0;i<n;i++) for(j=0;j<m;j++) scanf("%d",&req[i][j]);

    printf("Available resources:\n");
    for (j=0;j<m;j++) { scanf("%d",&avail[j]); work[j]=avail[j]; }

    // Initialize Finish
    for (i=0;i<n;i++) {
        int hasAlloc=0;
        for(j=0;j<m;j++) if(alloc[i][j]>0){hasAlloc=1;break;}
        finish[i] = hasAlloc ? 0 : 1;
    }

    // Detection loop
    int changed=1;
    while (changed) {
        changed=0;
        for (i=0;i<n;i++) {
            if (!finish[i]) {
                int ok=1;
                for(j=0;j<m;j++) if(req[i][j]>work[j]){ok=0;break;}
                if (ok) {
                    for(j=0;j<m;j++) work[j]+=alloc[i][j];
                    finish[i]=1; changed=1;
                }
            }
        }
    }

    int deadlock=0;
    printf("\nDeadlocked Processes: ");
    for (i=0;i<n;i++) if(!finish[i]){ printf("P%d ",i); deadlock=1; }
    if (!deadlock) printf("None - No Deadlock detected");
    printf("\n");
    return 0;
}

#include <stdio.h>
#define MAX 50

int main() {
    int pages[MAX], frames[MAX], lru_time[MAX];
    int n, f, i, j, found, faults=0, time=0;
    int lru_idx, min_time;

    printf("Enter number of pages: "); scanf("%d",&n);
    printf("Reference string:\n");
    for (i=0;i<n;i++) scanf("%d",&pages[i]);
    printf("Frame size: "); scanf("%d",&f);

    for (i=0;i<f;i++) { frames[i]=-1; lru_time[i]=0; }

    printf("\nRef | Frames\n----+--------\n");

    for (i=0;i<n;i++) {
        time++;
        found=-1;
        for (j=0;j<f;j++)
            if (frames[j]==pages[i]) { found=j; break; }

        if (found!=-1) {
            lru_time[found]=time;
        } else {
            // Find LRU or empty frame
            lru_idx=0; min_time=lru_time[0];
            for (j=1;j<f;j++)
                if (lru_time[j]<min_time) { min_time=lru_time[j]; lru_idx=j; }
            frames[lru_idx]=pages[i];
            lru_time[lru_idx]=time;
            faults++;
        }

        printf(" %2d | ",pages[i]);
        for (j=0;j<f;j++)
            frames[j]==-1 ? printf(" - ") : printf("%2d ",frames[j]);
        if (found==-1) printf(" <-- FAULT");
        printf("\n");
    }
    printf("\nTotal Page Faults = %d\n", faults);
    return 0;
}

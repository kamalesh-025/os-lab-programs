#include <stdio.h>
#define MAX 50

int main() {
    int pages[MAX], frames[MAX], freq[MAX], load_time[MAX];
    int n, f, i, j, found, faults=0, time=0;
    int lfu_idx, min_freq;

    printf("Enter number of pages: "); scanf("%d",&n);
    printf("Reference string:\n");
    for (i=0;i<n;i++) scanf("%d",&pages[i]);
    printf("Frame size: "); scanf("%d",&f);

    for (i=0;i<f;i++) { frames[i]=-1; freq[i]=0; load_time[i]=0; }

    printf("\nRef | Frames\n----+--------\n");

    for (i=0;i<n;i++) {
        time++;
        found=-1;
        for (j=0;j<f;j++)
            if (frames[j]==pages[i]) { found=j; break; }

        if (found!=-1) {
            freq[found]++;
        } else {
            // Find LFU frame
            lfu_idx=0;
            for (j=0;j<f;j++) {
                if (frames[j]==-1) { lfu_idx=j; break; }
                if (freq[j]<freq[lfu_idx] ||
                   (freq[j]==freq[lfu_idx] && load_time[j]<load_time[lfu_idx]))
                    lfu_idx=j;
            }
            frames[lfu_idx]=pages[i];
            freq[lfu_idx]=1;
            load_time[lfu_idx]=time;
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

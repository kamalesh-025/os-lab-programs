#include <stdio.h>
#define MAX 50

int main() {
    int pages[MAX], frames[MAX];
    int n, f, i, j, found, faults=0, ptr=0;

    printf("Enter number of pages in reference string: ");
    scanf("%d", &n);
    printf("Enter reference string:\n");
    for (i=0; i<n; i++) scanf("%d", &pages[i]);
    printf("Enter frame size: "); scanf("%d", &f);

    for (i=0; i<f; i++) frames[i] = -1;

    printf("\nRef | Frames\n");
    printf("----+--------\n");

    for (i=0; i<n; i++) {
        found = 0;
        for (j=0; j<f; j++)
            if (frames[j] == pages[i]) { found=1; break; }

        if (!found) {
            frames[ptr] = pages[i];
            ptr = (ptr+1) % f;
            faults++;
        }

        printf(" %2d | ", pages[i]);
        for (j=0; j<f; j++)
            if (frames[j]==-1) printf(" - ");
            else printf("%2d ", frames[j]);
        if (!found) printf(" <-- FAULT");
        printf("\n");
    }
    printf("\nTotal Page Faults = %d\n", faults);
    return 0;
}

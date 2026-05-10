#include <stdio.h>
#define MAX 20

int main() {
    int page_size, mem_size, num_pages, i;
    int page_table[MAX];
    int logical_addr, page_num, offset, frame_num, phys_addr;

    printf("Enter Physical Memory Size (bytes): ");
    scanf("%d", &mem_size);
    printf("Enter Page Size (bytes): ");
    scanf("%d", &page_size);

    num_pages = mem_size / page_size;
    printf("Number of Frames: %d\n", num_pages);

    printf("Enter Page Table entries (frame for each page):\n");
    int n_pages;
    printf("Number of pages in process: "); scanf("%d",&n_pages);
    for (i=0; i<n_pages; i++) {
        printf("Page %d -> Frame: ", i);
        scanf("%d", &page_table[i]);
    }

    printf("\nPage Table:\n");
    printf("Page No | Frame No\n");
    for (i=0; i<n_pages; i++)
        printf("   %d    |    %d\n", i, page_table[i]);

    printf("\nEnter Logical Address: "); scanf("%d",&logical_addr);

    page_num = logical_addr / page_size;
    offset   = logical_addr % page_size;

    if (page_num >= n_pages) {
        printf("Invalid Page Number! Page Fault.\n");
        return 1;
    }

    frame_num = page_table[page_num];
    phys_addr = (frame_num * page_size) + offset;

    printf("\nPage Number  = %d\n", page_num);
    printf("Page Offset  = %d\n", offset);
    printf("Frame Number = %d\n", frame_num);
    printf("Physical Address = %d\n", phys_addr);
    return 0;
}

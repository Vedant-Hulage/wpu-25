#include <stdio.h>

int main() {
    int pages[30], frames[10], recent[10];
    int m, n, i, j,found,pos,min,pageFaults = 0,hit=0;

    // Input
    printf("Enter number of pages: ");
    scanf("%d", &m);

    printf("Enter page reference string: ");
    for (i = 0; i < m; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &n);

    // Initialize frames with -1 (empty)
    for (i = 0; i < n; i++)
        frames[i] = -1;

    printf("\nPage\tFrames\n");

    // LRU processing
    for (i = 0; i < m; i++) {
         found = 0;

        // Check if page already exists in frame
        for (j = 0; j < n; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                hit++;
                recent[j] = i;     // Update recent usage
                break;
            }
        }

        // If page NOT found → Page Fault
        if (found == 0) {
            // If empty frame exists
            if (i < n) {
                frames[i] = pages[i];
                recent[i] = i;
            } else {
                // Find Least Recently Used
                min = recent[0];
                pos = 0;
                for (j = 1; j < n; j++) {
                    if (recent[j] < min) {
                        min = recent[j];
                        pos = j;
                    }
                }
                frames[pos] = pages[i];
                recent[pos] = i;
            }
            pageFaults++;
        }

        // Print current frame state
        printf("%d\t", pages[i]);
        for (j = 0; j < n; j++) {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
         if(found == 0)
            printf(" (Fault)");
        else
            printf(" (Hit)");

        printf("\n");
    }

    // Output total faults
    printf("\nTotal Page Faults = %d\n", pageFaults);
    printf("Total Page Hits = %d\n", hit);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

int main() {
    int *frames, *pages;
    int n, m, pageFaults = 0, next = 0,hit=0;
    int i, j, found;

    // Input: number of frames
    printf("Enter number of frames: ");
    scanf("%d", &n);

    // Input: number of pages
    printf("Enter number of pages: ");
    scanf("%d", &m);

    // Dynamically allocate memory
    frames = (int *)malloc(n * sizeof(int));
    pages  = (int *)malloc(m * sizeof(int));

    // Input page reference sequence
    printf("Enter the page reference string:\n");
    for(i = 0; i < m; i++) {
        scanf("%d", &pages[i]);
    }

    // Initialize frames to empty
    for(i = 0; i < n; i++) {
        frames[i] = -1;
    }

    printf("\n--- FIFO Page Replacement ---\n\n");

    // Process each page
    for(i = 0; i < m; i++) {
        found = 0;

        // Check if page already present
        for(j = 0; j < n; j++) {
            if(frames[j] == pages[i]) {
                found = 1; 
                hit++; // Hit
                break;
            }
        }

        // If not found, it's a page fault
        if(found == 0) {
            frames[next] = pages[i];
            next = (next + 1) % n;   // Circular increment
            pageFaults++;
        }

        // Display frame contents
        printf("Page %2d --> ", pages[i]);
        for(j = 0; j < n; j++) {
            if(frames[j] != -1)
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

    // Final fault count
    printf("\nTotal Page Faults = %d\n", pageFaults);
    printf("Total Page Hits = %d\n", hit);


    // Free memory
    free(frames);
    free(pages);

    return 0;
}

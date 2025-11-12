#include <stdio.h>
#include <stdbool.h>

int n, m;

bool safety(int p[n], int avail[m], int max[n][m], int alloc[n][m], int need[n][m], int safeSeq[n]) 
{
    int work[m];
    bool finish[n];

    for (int i = 0; i < m; i++)
        work[i] = avail[i];

    for (int i = 0; i < n; i++)
        finish[i] = false;

    int count = 0;
    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int j;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j])
                        break;
                }
                if (j == m) {
                    for (int k = 0; k < m; k++)
                        work[k] += alloc[i][k];
                    safeSeq[count] = i+1;
                    finish[i] = true;
                    found = true;
                    count++;
                }
            }
        }
        if (!found)
            break;
    }

    if (count == n) {
        printf("\nSystem is in SAFE state.\nSafe Sequence: ");
        for (int i = 0; i < n; i++)
            printf("P%d ", safeSeq[i]);
        printf("\n");
        return true;
    }

    printf("\nSystem is in UNSAFE state!\n");
    return false;
}

bool resourceRequest(int proc-1, int request[], int avail[m], int max[n][m], int alloc[n][m], int need[n][m], int safeSeq[n]) 
{
    printf("\nProcessing request for P%d...\n", proc);

    for (int i = 0; i < m; i++) {
        if (request[i] > need[proc][i]) {
            printf("Error: Request exceeds maximum claim.\n");
            return false;
        }
    }

    for (int i = 0; i < m; i++) {
        if (request[i] > avail[i]) {
            printf("Process must wait due to unavailable resources.\n");
            return false;m
        }
    }

    for (int i = 0; i < m; i++) {
        avail[i] -= request[i];
        alloc[proc][i] += request[i];
        need[proc][i] -= request[i];
    }

    if (safety(NULL, avail, max, alloc, need, safeSeq)) {
        printf("Request GRANTED. System remains safe.\n");
        return true;
    }

    for (int i = 0; i < m; i++) {
        avail[i] += request[i];
        alloc[proc][i] -= request[i];
        need[proc][i] += request[i];
    }

    printf("Request DENIED. Unsafe state avoided.\n");
    return false;
}

int main() {
    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resource types: ");
    scanf("%d", &m);

    int p[n], avail[m], max[n][m], alloc[n][m], need[n][m], safeSeq[n];

    for (int i = 0; i < n; i++)
        p[i] = i+1;

    printf("Enter available resources:\n");
    for (int i = 0; i < m; i++) {
        printf("Resource %d: ", i);
        scanf("%d", &avail[i]);
    }

    printf("Enter maximum requirement matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            scanf("%d", &max[i][j]);
    }

    printf("Enter allocation matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    printf("\nCalculated Need Matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            printf("%d ", need[i][j]);
        printf("\n");
    }

    safety(p, avail, max, alloc, need, safeSeq);

    int reqProc;
    int request[m];

    printf("\nEnter process number making request (1 to %d): ", n );
    scanf("%d", &reqProc);

    printf("Enter request vector:\n");
    for (int i = 0; i < m; i++)
        scanf("%d", &request[i]);

    resourceRequest(reqProc, request, avail, max, alloc, need, safeSeq);

    return 0;
}

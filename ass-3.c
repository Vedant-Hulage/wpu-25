#include <stdio.h>

int main() {
    int num, i, j;
    printf("Enter number of processes: ");
    scanf("%d", &num);

    int p[num], at[num], bt[num], ct[num], tat[num], wt[num];
    int total_tat = 0, total_wt = 0;

    for (i = 0; i < num; i++) {
        p[i] = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", p[i]);
        scanf("%d %d", &at[i], &bt[i]);
    }

    for (i = 0; i < num - 1; i++) {
        for (j = 0; j < num - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                int temp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp;

                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

    ct[0] = at[0] + bt[0];
    for (i = 1; i < num; i++) {
        if (at[i] > ct[i - 1])
            ct[i] = at[i] + bt[i];
        else
            ct[i] = ct[i - 1] + bt[i];
    }

    for (i = 0; i < num; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        total_tat += tat[i];
        total_wt += wt[i];
    }

    printf("\nGantt Chart:\n ");
    for (i = 0; i < num; i++) {
        printf("  P%d  |", p[i]);
    }

    printf("\n ");
    for (i = 0; i < num; i++) {
        printf("-------");
    }

    printf("\n0");
    for (i = 0; i < num; i++) {
        printf("\t%d", ct[i]);
    }

    printf("\n\nProcess info\n");
    printf("Process\tAT\tBT\tCT\tTAT\tWT\n");
    for (i = 0; i < num; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", p[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    float avg_tat = (float)total_tat / num;
    float avg_wt = (float)total_wt / num;

    printf("\nAverage Turnaround Time = %.2f", avg_tat);
    printf("\nAverage Waiting Time = %.2f\n", avg_wt);

    return 0;
}


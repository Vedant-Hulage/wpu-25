#include <stdio.h>

void srtf(int at[], int bt[], int n);

int main() {
    int at[20], bt[20], n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Arrival time of P%d: ", i + 1);
        scanf("%d", &at[i]);
        printf("Burst time of P%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    srtf(at, bt, n);

    return 0;
}

void srtf(int at[], int bt[], int n) {
    int rt[20], ct[20], tat[20], wt[20];
    int completed = 0, time = 0, shortest;
    int cflag[20] = {0};
    float avg_tat = 0, avg_wt = 0;

    int gantt_process[100], gantt_time[100], gc_count = 0;

    for (int i = 0; i < n; i++)
        rt[i] = bt[i];

    for (time = 0; completed < n; time++) {
        shortest = -1;
        int min_remaining = 9999;

        for (int i = 0; i < n; i++) {
            if (at[i] <= time && cflag[i] == 0 && rt[i] < min_remaining && rt[i] > 0) {
                min_remaining = rt[i];
                shortest = i;
            }
        }

        if (shortest == -1)continue;

        if (gc_count == 0 || gantt_process[gc_count - 1] != shortest + 1) {
            gantt_process[gc_count] = shortest + 1; 
            gantt_time[gc_count] = time;          
            gc_count++;
        }

        rt[shortest]--;

        if (rt[shortest] == 0) {
            completed++;
            cflag[shortest] = 1;
            ct[shortest] = time + 1;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];

            avg_tat += tat[shortest];
            avg_wt += wt[shortest];
        }
    }
    gantt_time[gc_count] = time;

    printf("\nSRTF Scheduling:\n");
    printf("Processes\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);

    printf("\nAverage Turnaround Time: %.2f", avg_tat / n);
    printf("\nAverage Waiting Time: %.2f\n", avg_wt / n);

    printf("\nGantt Chart:\n");

    for (int i = 0; i < gc_count; i++) {
        printf("  P%d  ", gantt_process[i]);
    }
    printf("\n");

    for (int i = 0; i <= gc_count; i++) {
        printf("%d\t", gantt_time[i]);
    }
    printf("\n");
}


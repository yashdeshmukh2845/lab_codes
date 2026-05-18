#include <stdio.h>

int main() {
    int n, i, time = 0, count = 0;
    float total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[100], bt[100], pr[100];
    int ct[100], wt[100], tat[100], completed[100];

    // Input
    for(i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i+1);

        printf("Arrival Time: ");
        scanf("%d", &at[i]);

        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        printf("Priority (smaller number = higher priority): ");
        scanf("%d", &pr[i]);

        completed[i] = 0;
    }

    while(count < n) {
        int pos = -1;
        int highest_priority = 9999;

        // Find highest priority among arrived processes
        for(i = 0; i < n; i++) {
            if(at[i] <= time && completed[i] == 0) {
                if(pr[i] < highest_priority) {
                    highest_priority = pr[i];
                    pos = i;
                }
            }
        }

        // If no process has arrived
        if(pos == -1) {
            time++;
        }
        else {
            ct[pos] = time + bt[pos];
            wt[pos] = ct[pos] - at[pos] - bt[pos];
            tat[pos] = ct[pos] - at[pos];

            total_wt += wt[pos];
            total_tat += tat[pos];

            time = ct[pos];
            completed[pos] = 1;
            count++;
        }
    }

    printf("\nProcess\tAT\tBT\tPR\tCT\tWT\tTAT\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], pr[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
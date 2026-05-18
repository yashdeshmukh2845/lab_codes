#include <stdio.h>

int main() {
    int n, i, j, time = 0, min, pos;
    float total_wt = 0, total_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[100], bt[100], wt[100], tat[100], ct[100], completed[100];

    // Input
    for(i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i+1);
        printf("Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Burst Time: ");
        scanf("%d", &bt[i]);
        completed[i] = 0;   // Mark all as not completed
    }

    int count = 0;

    while(count < n) {
        min = 9999;
        pos = -1;

        // Find shortest job among arrived processes
        for(i = 0; i < n; i++) {
            if(at[i] <= time && completed[i] == 0) {
                if(bt[i] < min) {
                    min = bt[i];
                    pos = i;
                }
            }
        }

        // If no process has arrived yet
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

    printf("\nProcess\tAT\tBT\tCT\tWT\tTAT\n");

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], ct[i], wt[i], tat[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
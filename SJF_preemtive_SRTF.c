#include <stdio.h>

int main() {
    int n, i, time = 0, remain, min, pos;
    int at[100], bt[100], rt[100];
    int ct[100], wt[100], tat[100];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input Arrival Time and Burst Time
    for(i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i+1);

        printf("Arrival Time: ");
        scanf("%d", &at[i]);

        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        rt[i] = bt[i];   // Remaining time
    }

    remain = n;

    while(remain > 0) {

        min = 9999;
        pos = -1;

        // Find process with shortest remaining time
        for(i = 0; i < n; i++) {

            if(at[i] <= time && rt[i] > 0 && rt[i] < min) {
                min = rt[i];
                pos = i;
            }

        }

        if(pos == -1) {
            time++;  // CPU idle
        }
        else {
            rt[pos]--;
            time++;

            // Process finished
            if(rt[pos] == 0) {

                ct[pos] = time;
                tat[pos] = ct[pos] - at[pos];
                wt[pos] = tat[pos] - bt[pos];

                remain--;
            }
        }
    }

    float total_wt = 0, total_tat = 0;

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++) {

        total_wt += wt[i];
        total_tat += tat[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
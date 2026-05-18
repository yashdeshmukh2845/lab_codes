#include <stdio.h>

int main() {
    int n, tq, i;
    int at[100], bt[100], rt[100];
    int ct[100], wt[100], tat[100];
    int time = 0, remain;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("\nProcess P%d\n", i+1);

        printf("Arrival Time: ");
        scanf("%d", &at[i]);

        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        rt[i] = bt[i];
    }

    printf("\nEnter Time Quantum: ");
    scanf("%d", &tq);

    remain = n;

    while(remain > 0) {

        int executed = 0;

        printf("\nTime = %d\n", time);
        printf("Ready Queue: ");

        int empty = 1;
        for(i = 0; i < n; i++) {
            if(rt[i] > 0 && at[i] <= time) {
                printf("P%d ", i+1);
                empty = 0;
            }
        }
        if(empty) printf("Empty");
        printf("\n");

        for(i = 0; i < n; i++) {

            if(rt[i] > 0 && at[i] <= time) {

                executed = 1;

                //  CHANGE 2: Show execution
                printf("Executing P%d\n", i+1);

                if(rt[i] > tq) {
                    time += tq;
                    rt[i] -= tq;
                }
                else {
                    time += rt[i];
                    ct[i] = time;
                    rt[i] = 0;
                    remain--;
                }

                for(int j = 0; j < n; j++) {
                    if(j != i && rt[j] > 0 && at[j] <= time) {
                        wt[j] += (rt[i] > tq ? tq : bt[i]);  
                    }
                }
            }
        }

        if(executed == 0) {
            printf("CPU Idle\n");
            time++;
        }
    }

    float total_wt = 0, total_tat = 0;

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++) {

        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        total_wt += wt[i];
        total_tat += tat[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt/n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat/n);

    return 0;
}
#include <stdio.h>

int main()
{
    int n, i;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[100], bt[100], pr[100];
    int rt[100], ct[100], wt[100], tat[100];

    // Input
    for(i = 0; i < n; i++)
    {
        printf("\nProcess P%d\n", i+1);

        printf("Arrival Time: ");
        scanf("%d", &at[i]);

        printf("Burst Time: ");
        scanf("%d", &bt[i]);

        printf("Priority (smaller number = higher priority): ");
        scanf("%d", &pr[i]);

        rt[i] = bt[i];   // Remaining time
    }

    int completed = 0;
    int time = 0;

    // Preemptive Priority Scheduling
    while(completed < n)
    {
        int pos = -1;
        int highest_priority = 9999;

        // Find highest priority process
        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rt[i] > 0)
            {
                if(pr[i] < highest_priority)
                {
                    highest_priority = pr[i];
                    pos = i;
                }
            }
        }

        // CPU Idle
        if(pos == -1)
        {
            printf("Time %d : CPU Idle\n", time);
            time++;
        }
        else
        {
            // Execute process for 1 unit
            printf("Time %d : P%d executing\n", time, pos+1);

            rt[pos]--;

            time++;

            // Process completed
            if(rt[pos] == 0)
            {
                completed++;

                ct[pos] = time;

                tat[pos] = ct[pos] - at[pos];

                wt[pos] = tat[pos] - bt[pos];
            }
        }
    }

    float total_wt = 0, total_tat = 0;

    printf("\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        total_wt += wt[i];
        total_tat += tat[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               i+1, at[i], bt[i], pr[i],
               ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Waiting Time = %.2f",
           total_wt / n);

    printf("\nAverage Turnaround Time = %.2f\n",
           total_tat / n);

    return 0;
}
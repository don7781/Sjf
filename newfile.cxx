#include <stdio.h>

int main() {
    int at[10], bt[10], pr[10];
    int n, i, j, temp, time = 0, count;
    int over = 0, sum_wait = 0, sum_turnaround = 0;
    float avgwait, avgturn;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter Arrival Time and Burst Time for process %d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        pr[i] = i + 1;
    }

    // Sort by Arrival Time
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (at[i] > at[j]) {
                temp = at[i]; at[i] = at[j]; at[j] = temp;
                temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                temp = pr[i]; pr[i] = pr[j]; pr[j] = temp;
            }
        }
    }

    printf("\nProcess\tAT\tBT\tST\tET\tWT\tTAT\n");

    while (over < n) {
        count = 0;

        // Count processes that have arrived
        for (i = over; i < n; i++) {
            if (at[i] <= time)
                count++;
            else
                break;
        }

        // Sort by Burst Time among available processes
        if (count > 1) {
            for (i = over; i < over + count - 1; i++) {
                for (j = i + 1; j < over + count; j++) {
                    if (bt[i] > bt[j]) {
                        temp = at[i]; at[i] = at[j]; at[j] = temp;
                        temp = bt[i]; bt[i] = bt[j]; bt[j] = temp;
                        temp = pr[i]; pr[i] = pr[j]; pr[j] = temp;
                    }
                }
            }
        }

        int start_time = time;
        time += bt[over];   // Process executes completely
        int end_time = time;

        int waiting_time = start_time - at[over];
        int turnaround_time = end_time - at[over];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pr[over], at[over], bt[over], start_time, end_time,
               waiting_time, turnaround_time);

        sum_wait += waiting_time;
        sum_turnaround += turnaround_time;
        over++;
    }

    avgwait = (float)sum_wait / n;
    avgturn = (float)sum_turnaround / n;

    printf("\nAverage Waiting Time = %.2f\n", avgwait);
    printf("Average Turnaround Time = %.2f\n", avgturn);

    return 0;
}
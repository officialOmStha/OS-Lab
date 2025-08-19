// Simulating Round Robin Scheduling algorythm in C.

#include <stdio.h>

int main() {
    int n, i, time_quantum;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int arrival[n], burst[n], remaining[n], wait[n], turnaround[n];
    float total_wait = 0, total_turnaround = 0;

    // Input arrival and burst times
    for (i = 0; i < n; i++) {
        printf("Enter arrival time of process P%d: ", i+1);
        scanf("%d", &arrival[i]);
        printf("Enter burst time of process P%d: ", i+1);
        scanf("%d", &burst[i]);
        remaining[i] = burst[i];  // remaining burst time
        wait[i] = 0;
    }

    printf("Enter time quantum: ");
    scanf("%d", &time_quantum);

    int time = 0, done;
    do {
        done = 1;
        for (i = 0; i < n; i++) {
            if (remaining[i] > 0) {
                done = 0;  // There is still a process left
                if (remaining[i] > time_quantum) {
                    time += time_quantum;
                    remaining[i] -= time_quantum;
                } else {
                    time += remaining[i];
                    wait[i] = time - arrival[i] - burst[i];
                    if (wait[i] < 0) wait[i] = 0;  // no negative waiting
                    remaining[i] = 0;
                }
            }
        }
    } while (!done);

    // Calculate turnaround time
    for (i = 0; i < n; i++) {
        turnaround[i] = burst[i] + wait[i];
        total_wait += wait[i];
        total_turnaround += turnaround[i];
    }

    // Print results
    printf("\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", i+1, arrival[i], burst[i], wait[i], turnaround[i]);
    }

    printf("\nAverage Waiting Time: %.2f\n", total_wait / n);
    printf("Average Turnaround Time: %.2f\n", total_turnaround / n);

    return 0;
}


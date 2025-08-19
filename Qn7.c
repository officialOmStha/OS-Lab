//simulating SJF Shortest Job First schduling algorythm in C.

#include <stdio.h>

int main() {
    int n, i, j;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int arrival[n], burst[n], wait[n], turnaround[n], completed[n];
    float total_wait = 0, total_turnaround = 0;

    // Input arrival and burst times
    for (i = 0; i < n; i++) {
        printf("Enter arrival time of process P%d: ", i+1);
        scanf("%d", &arrival[i]);
        printf("Enter burst time of process P%d: ", i+1);
        scanf("%d", &burst[i]);
        completed[i] = 0;  // mark all processes as not completed
    }

    int time = 0, completed_count = 0;

    while (completed_count < n) {
        int idx = -1;
        int min_burst = 1e9;

        // Find process with shortest burst time that has arrived and not completed
        for (i = 0; i < n; i++) {
            if (!completed[i] && arrival[i] <= time && burst[i] < min_burst) {
                min_burst = burst[i];
                idx = i;
            }
        }

        if (idx != -1) {
            wait[idx] = time - arrival[idx];
            if (wait[idx] < 0) wait[idx] = 0;
            turnaround[idx] = wait[idx] + burst[idx];
            time += burst[idx];
            completed[idx] = 1;
            completed_count++;
        } else {
            time++;  // No process arrived yet, increment time
        }
    }

    // Print results
    printf("\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", i+1, arrival[i], burst[i], wait[i], turnaround[i]);
        total_wait += wait[i];
        total_turnaround += turnaround[i];
    }

    printf("\nAverage Waiting Time: %.2f\n", total_wait / n);
    printf("Average Turnaround Time: %.2f\n", total_turnaround / n);

    return 0;
}


//simulating first come first serced (FCFS) FIFO scheduling algorithm in C.

#include <stdio.h>

int main() {
    int n, i;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int arrival[n], burst[n], wait[n], turnaround[n];
    float total_wait = 0, total_turnaround = 0;

    // Input arrival and burst times
    for (i = 0; i < n; i++) {
        printf("Enter arrival time of process P%d: ", i+1);
        scanf("%d", &arrival[i]);
        printf("Enter burst time of process P%d: ", i+1);
        scanf("%d", &burst[i]);
    }

    int service_time[n];
    service_time[0] = arrival[0];
    wait[0] = 0;  // first process has no waiting

    // Calculate waiting time
    for (i = 1; i < n; i++) {
        service_time[i] = service_time[i-1] + burst[i-1];
        wait[i] = service_time[i] - arrival[i];
        if (wait[i] < 0) wait[i] = 0;  // no negative waiting
    }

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

    printf("\nAverage Waiting Time: %.2f\n", total_wait/n);
    printf("Average Turnaround Time: %.2f\n", total_turnaround/n);

    return 0;
}



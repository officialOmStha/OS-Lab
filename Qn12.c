//Implementation of deadlock detection algorithm

#include <stdio.h>
#include <stdbool.h>

int main() {
    int n, m;  // n = number of processes, m = number of resource types
    int i, j, k;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resource types: ");
    scanf("%d", &m);

    int alloc[n][m], request[n][m], avail[m];
    bool finish[n];

    // Input Allocation Matrix
    printf("Enter Allocation Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    // Input Request Matrix
    printf("Enter Request Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &request[i][j]);

    // Input Available Resources
    printf("Enter Available Resources (%d):\n", m);
    for (i = 0; i < m; i++)
        scanf("%d", &avail[i]);

    // Initialize finish array
    for (i = 0; i < n; i++)
        finish[i] = false;

    int progress;
    do {
        progress = 0;
        for (i = 0; i < n; i++) {
            if (!finish[i]) {
                bool canProceed = true;
                for (j = 0; j < m; j++) {
                    if (request[i][j] > avail[j]) {
                        canProceed = false;
                        break;
                    }
                }
                if (canProceed) {
                    // Process i can finish
                    for (k = 0; k < m; k++)
                        avail[k] += alloc[i][k];
                    finish[i] = true;
                    progress = 1;  // progress made
                }
            }
        }
    } while (progress);

    // Check for deadlock
    bool deadlock = false;
    printf("\nProcesses in deadlock: ");
    for (i = 0; i < n; i++) {
        if (!finish[i]) {
            printf("P%d ", i);
            deadlock = true;
        }
    }

    if (!deadlock)
        printf("None. No deadlock detected.\n");
    else
        printf("\nDeadlock detected.\n");

    return 0;
}


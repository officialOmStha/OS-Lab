#include <stdio.h>
#include <stdbool.h>

int main() {
    int n, m; // number of processes and resources
    int i, j, p, r, count;

    printf("Enter number of processes: ");
    scanf("%d", &n);
    printf("Enter number of resources: ");
    scanf("%d", &m);

    int alloc[n][m], max[n][m], need[n][m], avail[m];
    bool finish[n];
    int safeSeq[n];

    // Input Allocation Matrix
    printf("Enter Allocation Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &alloc[i][j]);

    // Input Max Matrix
    printf("Enter Max Matrix (%d x %d):\n", n, m);
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            scanf("%d", &max[i][j]);

    // Input Available Resources
    printf("Enter Available Resources (%d):\n", m);
    for (i = 0; i < m; i++)
        scanf("%d", &avail[i]);

    // Calculate Need Matrix
    for (i = 0; i < n; i++)
        for (j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    // Initialize finish array
    for (i = 0; i < n; i++)
        finish[i] = false;

    count = 0;

    while (count < n) {
        bool found = false;
        for (p = 0; p < n; p++) {
            if (!finish[p]) {
                bool canAllocate = true;
                for (r = 0; r < m; r++) {
                    if (need[p][r] > avail[r]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    for (r = 0; r < m; r++)
                        avail[r] += alloc[p][r];

                    safeSeq[count++] = p;
                    finish[p] = true;
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            printf("\nSystem is in UNSAFE state! Deadlock may occur.\n");
            return 0;
        }
    }

    // Print safe sequence
    printf("\nSystem is in SAFE state.\nSafe Sequence: ");
    for (i = 0; i < n; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");

    return 0;
}


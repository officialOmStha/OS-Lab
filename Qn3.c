// Use of multiple fork()

#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Original Process: PID = %d, Parent PID = %d\n", getpid(), getppid());

    fork();   // First fork
    printf("After first fork: PID = %d, Parent PID = %d\n", getpid(), getppid());

    fork();   // Second fork
    printf("After second fork: PID = %d, Parent PID = %d\n", getpid(), getppid());

    return 0;
}


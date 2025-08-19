#include <stdio.h>
#include <unistd.h>   // for getpid()

int main() {
    // getpid() returns the process ID of the current process
    pid_t pid = getpid();

    printf("Process created successfully!\n");
    printf("Process ID: %d\n", pid);

    return 0;
}




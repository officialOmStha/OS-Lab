//program getting an id of process

#include <stdio.h>
#include <unistd.h>   // for getpid()

int main() {
    printf("The Process ID (PID) of this program is: %d\n", getpid());
    return 0;
}


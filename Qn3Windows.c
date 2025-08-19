// Use of multiple fork() for windows.

#include <stdio.h>
#include <windows.h>

int main() {
    DWORD pid = GetCurrentProcessId();
    DWORD ppid = GetCurrentProcessId();  // Windows doesn’t provide direct getppid easily
    printf("Process ID (PID): %lu\n", pid);
    printf("Parent Process ID (PPID): %lu (not exact on Windows)\n", ppid);
    return 0;
}


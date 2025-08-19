#include <windows.h>
#include <stdio.h>

int main() {
    HANDLE hPipe;
    char buffer[128];
    DWORD read;

    // Open the named pipe created by server
    hPipe = CreateFile(
        TEXT("\\\\.\\pipe\\MyPipe"),  // Same name
        GENERIC_READ,                 // Read access
        0,                            // No sharing
        NULL,                         // Default security
        OPEN_EXISTING,                // Must exist
        0,                            // Default attributes
        NULL);                        // No template

    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("Failed to connect to pipe. Error: %lu\n", GetLastError());
        return 1;
    }

    // Read from pipe
    ReadFile(hPipe, buffer, sizeof(buffer), &read, NULL);
    printf("Message received from server: %s\n", buffer);

    // Close handle
    CloseHandle(hPipe);
    return 0;
}




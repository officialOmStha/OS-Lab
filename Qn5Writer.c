// implement IPC technique
#include <windows.h>
#include <stdio.h>

int main() {
    HANDLE hPipe;
    char buffer[] = "Hello from Named Pipe Server!";
    DWORD written;

    // Create a named pipe
    hPipe = CreateNamedPipe(
        TEXT("\\\\.\\pipe\\MyPipe"),  // Pipe name
        PIPE_ACCESS_OUTBOUND,         // Write-only
        PIPE_TYPE_BYTE | PIPE_WAIT,   // Byte stream
        1,                            // Max instances
        0,                            // Output buffer size
        0,                            // Input buffer size
        0,                            // Default timeout
        NULL);                        // Security attributes

    if (hPipe == INVALID_HANDLE_VALUE) {
        printf("CreateNamedPipe failed. Error: %lu\n", GetLastError());
        return 1;
    }

    printf("Waiting for client to connect...\n");

    // Wait for client connection
    BOOL result = ConnectNamedPipe(hPipe, NULL);
    if (!result) {
        printf("ConnectNamedPipe failed. Error: %lu\n", GetLastError());
        CloseHandle(hPipe);
        return 1;
    }

    // Write message to client
    WriteFile(hPipe, buffer, sizeof(buffer), &written, NULL);
    printf("Message sent to client: %s\n", buffer);

    // Close pipe
    CloseHandle(hPipe);
    return 0;
}


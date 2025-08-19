// thread creation

#include <stdio.h>
#include <windows.h>

// Thread function
DWORD WINAPI MyThreadFunction(LPVOID lpParam) {
    printf("Hello from thread! Thread ID = %lu\n", GetCurrentThreadId());
    return 0;
}

int main() {
    HANDLE hThread;      // Handle to the thread
    DWORD threadId;      // Thread ID

    // Create a thread
    hThread = CreateThread(
        NULL,              // default security attributes
        0,                 // default stack size
        MyThreadFunction,  // thread function
        NULL,              // parameter to thread function
        0,                 // default creation flags
        &threadId);        // returns the thread identifier

    if (hThread == NULL) {
        printf("Thread creation failed. Error: %lu\n", GetLastError());
        return 1;
    }

    printf("Main thread: Created thread with ID = %lu\n", threadId);

    // Wait for the thread to finish
    WaitForSingleObject(hThread, INFINITE);

    // Close thread handle
    CloseHandle(hThread);

    printf("Main thread: Thread finished execution.\n");

    return 0;
}


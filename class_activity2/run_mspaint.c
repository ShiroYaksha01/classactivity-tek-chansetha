#include <windows.h>
#include <stdio.h>

int main() {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;
    
    // Initialize structures
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    
    // Path to mspaint.exe
    // Common locations:
    // C:\Windows\System32\mspaint.exe (64-bit)
    // C:\Windows\SysWOW64\mspaint.exe (32-bit on 64-bit system)
    char command[] = "C:\\Windows\\System32\\mspaint.exe";
    
    printf("Attempting to launch mspaint.exe...\n");
    printf("Parent Process ID: %lu\n", GetCurrentProcessId());
    
    // Create the child process
    if (!CreateProcess(
        NULL,           // No module name (use command line)
        command,        // Command line
        NULL,           // Process handle not inheritable
        NULL,           // Thread handle not inheritable
        FALSE,          // Set handle inheritance to FALSE
        0,              // No creation flags
        NULL,           // Use parent's environment block
        NULL,           // Use parent's starting directory
        &si,            // Pointer to STARTUPINFO structure
        &pi)            // Pointer to PROCESS_INFORMATION structure
    ) {
        printf("CreateProcess failed (%lu).\n", GetLastError());
        
        // Try alternative path for 32-bit systems or WOW64
        printf("\nTrying alternative path...\n");
        char alt_command[] = "C:\\Windows\\SysWOW64\\mspaint.exe";
        
        if (!CreateProcess(NULL, alt_command, NULL, NULL, FALSE, 0, 
                          NULL, NULL, &si, &pi)) {
            printf("Alternative CreateProcess also failed (%lu).\n", GetLastError());
            
            // Try using just "mspaint.exe" to let Windows find it
            printf("\nTrying system PATH...\n");
            char simple_command[] = "mspaint.exe";
            
            if (!CreateProcess(NULL, simple_command, NULL, NULL, FALSE, 0,
                              NULL, NULL, &si, &pi)) {
                printf("All attempts failed (%lu).\n", GetLastError());
                return 1;
            }
        }
    }
    
    printf("\nSuccess! MSPaint launched.\n");
    printf("Child Process ID: %lu\n", pi.dwProcessId);
    printf("Child Thread ID: %lu\n", pi.dwThreadId);
    printf("\nOpen Task Manager (Ctrl+Shift+Esc) and look at the Details tab.\n");
    printf("You can add a 'Parent PID' column to verify the parent-child relationship.\n");
    printf("\nPress Enter to close this program (mspaint will continue running)...\n");
    getchar();
    
    // Close process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    
    return 0;
}

#include <windows.h>
#include <stdio.h>

DWORD WINAPI ThreadFunc(LPVOID lpParam) {
    int id = *(int*)lpParam;
    printf("Thread %d running (Thread ID=%lu)\n", id, GetCurrentThreadId());
    Sleep(3000);
    return 0;
}

int main() {
    HANDLE threads[5];
    int ids[5] = {1, 2, 3, 4, 5};

    for (int i = 0; i < 5; i++) {
        threads[i] = CreateThread(
            NULL,
            0,
            ThreadFunc,
            &ids[i],
            0,
            NULL
        );
    }

    WaitForMultipleObjects(5, threads, TRUE, INFINITE);

    for (int i = 0; i < 5; i++) {
        CloseHandle(threads[i]);
    }

    return 0;
}

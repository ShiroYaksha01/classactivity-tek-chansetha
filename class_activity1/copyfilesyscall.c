#include <stdio.h>
#include <fcntl.h>      // for open()
#include <unistd.h>     // for read(), write(), close()
#include <stdlib.h>     // for exit()

int main() {
    int source_fd, dest_fd;
    ssize_t bytesRead, bytesWritten;
    char buffer[1024];  // buffer to store file data

    // Open source file (result.txt) in read-only mode
    source_fd = open("result.txt", O_RDONLY);
    if (source_fd < 0) {
        perror("Error opening source file");
        exit(1);
    }

    // Create or open destination file (copyresult.txt) with write permission
    dest_fd = open("copyresult.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        perror("Error creating destination file");
        close(source_fd);
        exit(1);
    }

    // Read from source and write to destination
    while ((bytesRead = read(source_fd, buffer, sizeof(buffer))) > 0) {
        bytesWritten = write(dest_fd, buffer, bytesRead);
        if (bytesWritten != bytesRead) {
            perror("Error writing to destination file");
            close(source_fd);
            close(dest_fd);
            exit(1);
        }
    }

    if (bytesRead < 0) {
        perror("Error reading from source file");
    }

    // Close both files
    close(source_fd);
    close(dest_fd);

    printf("File copied successfully using system calls!\n");

    return 0;
}


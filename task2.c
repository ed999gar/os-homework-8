#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

int main(void) {
    const char *filename = "data.txt";
    int fd;
    off_t size_before, size_after;
    char buffer[64];
    ssize_t bytes_read;

    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error opening file for writing: %s\n", strerror(errno));
        return 1;
    }

    const char *text = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (write(fd, text, 26) != 26) {
        fprintf(stderr, "Error writing to file: %s\n", strerror(errno));
        close(fd);
        return 1;
    }
    close(fd);

    fd = open(filename, O_RDWR);
    if (fd < 0) {
        fprintf(stderr, "Error reopening file: %s\n", strerror(errno));
        return 1;
    }

    size_before = lseek(fd, 0, SEEK_END);
    if (size_before < 0) {
        fprintf(stderr, "Error getting file size: %s\n", strerror(errno));
        close(fd);
        return 1;
    }
    printf("Initial file size: %ld bytes\n", (long)size_before);

    if (ftruncate(fd, 10) < 0) {
        fprintf(stderr, "Error truncating file: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    size_after = lseek(fd, 0, SEEK_END);
    if (size_after < 0) {
        fprintf(stderr, "Error getting new file size: %s\n", strerror(errno));
        close(fd);
        return 1;
    }
    printf("Truncated file size: %ld bytes\n", (long)size_after);

    if (lseek(fd, 0, SEEK_SET) < 0) {
        fprintf(stderr, "Error rewinding file: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        fprintf(stderr, "Error reading file: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    buffer[bytes_read] = '\0';
    printf("Remaining content: %s\n", buffer);

    close(fd);
    return 0;
}


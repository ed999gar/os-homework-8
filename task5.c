#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(void) {
    const char *filename = "sparse.bin";
    int fd;
    off_t size;

    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error opening file: %s\n", strerror(errno));
        return 1;
    }

    if (write(fd, "START", 5) != 5) {
        fprintf(stderr, "Error writing: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    if (lseek(fd, 1024 * 1024, SEEK_CUR) < 0) {
        fprintf(stderr, "Error seeking: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    if (write(fd, "END", 3) != 3) {
        fprintf(stderr, "Error writing: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    close(fd);

    fd = open(filename, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "Error reopening file: %s\n", strerror(errno));
        return 1;
    }

    size = lseek(fd, 0, SEEK_END);
    if (size < 0) {
        fprintf(stderr, "Error getting size: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    printf("Apparent file size: %ld bytes\n", (long)size);
    close(fd);
    return 0;
}

/*
The apparent file size reflects the logical offsets written to,
but disk usage remains small because the skipped regions contain
no allocated blocks—this is a sparse file.
*/


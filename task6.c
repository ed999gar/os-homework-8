#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(void) {
    const char *filename = "numbers.txt";
    int fd;
    char buffer[1024];
    ssize_t n;
    off_t offset = 0;
    int line_count = 0;
    off_t line4_start = -1;

    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open"); return 1; }

    for (int i = 1; i <= 10; i++) {
        char line[16];
        snprintf(line, sizeof(line), "%d\n", i);
        if (write(fd, line, strlen(line)) < 0) { perror("write"); close(fd); return 1; }
    }
    close(fd);

    fd = open(filename, O_RDWR);
    if (fd < 0) { perror("open"); return 1; }

    while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
        for (ssize_t i = 0; i < n; i++) {
            if (line_count == 3 && line4_start == -1) {
                line4_start = offset;
            }
            if (buffer[i] == '\n') line_count++;
            offset++;
        }
    }
    if (n < 0) { perror("read"); close(fd); return 1; }

    if (line4_start == -1) { fprintf(stderr, "Could not find line 4\n"); close(fd); return 1; }

    if (lseek(fd, line4_start, SEEK_SET) < 0) { perror("lseek"); close(fd); return 1; }

    off_t remainder_size = lseek(fd, 0, SEEK_END) - line4_start;
    if (remainder_size < 0) { perror("lseek"); close(fd); return 1; }

    char *remainder = malloc(remainder_size);
    if (!remainder) { perror("malloc"); close(fd); return 1; }

    if (lseek(fd, line4_start, SEEK_SET) < 0) { perror("lseek"); free(remainder); close(fd); return 1; }

    if (read(fd, remainder, remainder_size) != remainder_size) { perror("read remainder"); free(remainder); close(fd); return 1; }

    if (lseek(fd, line4_start, SEEK_SET) < 0) { perror("lseek"); free(remainder); close(fd); return 1; }

    const char *new_line = "100\n";
    if (write(fd, new_line, strlen(new_line)) != (ssize_t)strlen(new_line)) { perror("write new line"); free(remainder); close(fd); return 1; }

    if (write(fd, remainder + strlen("4\n"), remainder_size - strlen("4\n")) != remainder_size - (ssize_t)strlen("4\n")) {
        perror("write remainder"); free(remainder); close(fd); return 1;
    }

    free(remainder);
    close(fd);

    fd = open(filename, O_RDONLY);
    if (fd < 0) { perror("open"); return 1; }

    while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
        if (write(STDOUT_FILENO, buffer, n) != n) { perror("write stdout"); close(fd); return 1; }
    }
    close(fd);

    return 0;
}


#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(void) {
    const char *filename = "log.txt";
    int fd;
    char input[512];
    ssize_t n;
    char entry[600];
    pid_t pid = getpid();

    fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error opening file '%s': %s\n", filename, strerror(errno));
        return 1;
    }

    printf("Enter a log line: ");
    fflush(stdout);

    n = read(STDIN_FILENO, input, sizeof(input) - 1);
    if (n < 0) {
        fprintf(stderr, "Error reading input: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    input[n] = '\0';

    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n')
        input[len - 1] = '\0';

    snprintf(entry, sizeof(entry), "PID=%d: %s\n", pid, input);

    if (write(fd, entry, strlen(entry)) < 0) {
        fprintf(stderr, "Error writing to file: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    off_t pos = lseek(fd, 0, SEEK_CUR);
    if (pos < 0) {
        fprintf(stderr, "Error getting file offset: %s\n", strerror(errno));
        close(fd);
        return 1;
    }

    printf("Final file offset: %ld\n", (long)pos);

    close(fd);
    return 0;
}

/*
Explanation:
Even though the file is opened with O_APPEND, which forces each write() to
append at the end of the file, the file’s internal offset still advances
as if the data were written sequentially. Therefore, lseek(fd, 0, SEEK_CUR)
returns a growing offset value corresponding to the total file size after
each append, even though the actual writing position is always the end.
*/


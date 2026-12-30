#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 64
#endif

static int count_file(const char *path, long *lines, long *bytes, long *calls) {
    unsigned char buffer[BUFFER_SIZE];
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    *lines = *bytes = *calls = 0;
    for (;;) {
        ssize_t n;
        do {
            ++*calls;
            n = read(fd, buffer, sizeof buffer);
        } while (n < 0 && errno == EINTR);
        if (n < 0) { int saved = errno; close(fd); errno = saved; return -1; }
        if (n == 0) break;
        *bytes += n;
        for (ssize_t i = 0; i < n; ++i) if (buffer[i] == '\n') ++*lines;
    }
    if (close(fd) < 0) return -1;
    return 0;
}

int main(int argc, char **argv) {
    const char *path = argc > 1 ? argv[1] : "events.log";
    long lines, bytes, calls;
    if (count_file(path, &lines, &bytes, &calls) < 0) {
        perror("count_file");
        return 1;
    }
    printf("file: %s\nlines: %ld, bytes: %ld, read() calls: %ld (buffer %d bytes)\n",
           path, lines, bytes, calls, BUFFER_SIZE);
    return 0;
}
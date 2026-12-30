#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static void child_mode(const char *mode) {
    if (strcmp(mode, "exit0") == 0) _exit(0);
    if (strcmp(mode, "exit7") == 0) _exit(7);
    if (strcmp(mode, "signal") == 0) { raise(SIGKILL); _exit(128 + SIGKILL); }
    _exit(127);
}

static int run_job(const char *label, const char *mode, const char *program) {
    fflush(stdout); /* Avoid duplicating buffered parent output after fork(). */
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return -1; }
    if (pid == 0) {
        execl(program, program, "--child", mode, (char *)NULL);
        perror("execl");
        _exit(127);
    }
    int status;
    while (waitpid(pid, &status, 0) < 0) {
        if (errno == EINTR) continue;
        perror("waitpid");
        return -1;
    }
    if (WIFEXITED(status))
        printf("job %s: exited with status %d\n", label, WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("job %s: killed by signal %d\n", label, WTERMSIG(status));
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 3 && strcmp(argv[1], "--child") == 0) child_mode(argv[2]);
    if (run_job("A", "exit0", argv[0]) || run_job("B", "exit7", argv[0]) ||
        run_job("C", "signal", argv[0])) return 1;
    return 0;
}
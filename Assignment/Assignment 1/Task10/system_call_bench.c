#define _GNU_SOURCE
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define ITERATIONS 1000000L
#define FORK_ITERATIONS 1000L
static volatile uint64_t sink;

__attribute__((noinline)) static uint64_t ordinary_function(uint64_t x) {
    return x * UINT64_C(1664525) + UINT64_C(1013904223);
}
static double elapsed_ms(struct timespec a, struct timespec b) {
    return (b.tv_sec - a.tv_sec) * 1000.0 + (b.tv_nsec - a.tv_nsec) / 1.0e6;
}
static double now_block(void (*fn)(void)) {
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a); fn(); clock_gettime(CLOCK_MONOTONIC, &b);
    return elapsed_ms(a, b);
}
static void run_calls(void) {
    uint64_t v = 1;
    for (long i = 0; i < ITERATIONS; ++i) v = ordinary_function(v + (uint64_t)i);
    sink = v;
}
static void run_getpid(void) {
    long sum = 0;
    for (long i = 0; i < ITERATIONS; ++i) sum += syscall(SYS_getpid);
    sink = (uint64_t)sum;
}
static void run_fork_wait(void) {
    for (long i = 0; i < FORK_ITERATIONS; ++i) {
        pid_t p = fork();
        if (p < 0) { perror("fork"); _exit(1); }
        if (p == 0) _exit(0);
        int status;
        while (waitpid(p, &status, 0) < 0) if (errno != EINTR) { perror("waitpid"); _exit(1); }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) _exit(1);
    }
}
int main(void) {
    double ordinary = now_block(run_calls);
    double getpid = now_block(run_getpid);
    double fork_wait = now_block(run_fork_wait);
    printf("iterations: %ld ordinary calls, %ld getpid syscalls, %ld fork+wait pairs\n",
           ITERATIONS, ITERATIONS, FORK_ITERATIONS);
    printf("ordinary function loop: %.3f ms\n", ordinary);
    printf("getpid via syscall loop: %.3f ms (%.1f ns/call)\n", getpid,
           getpid * 1.0e6 / ITERATIONS);
    printf("fork()+wait() loop: %.3f ms (%.3f ms/pair)\n", fork_wait,
           fork_wait / FORK_ITERATIONS);
    return 0;
}
#include <stdio.h>

/* h1/h2 are conditional hit ratios; t1/t2/t3 are access times in ns. */
double avg_access(double h1, double t1, double h2, double t2, double t3) {
    return h1 * t1 + (1.0 - h1) * (h2 * t2 + (1.0 - h2) * t3);
}

int main(void) {
    struct Case { const char *name; double h1, h2; } cases[] = {
        {"A baseline", 0.9000, 0.9900},
        {"A plus 1% cache hit", 0.9100, 0.9900},
        {"A plus 0.1% memory hit", 0.9000, 0.9910},
        {"B", 0.9800, 0.9990},
        {"C", 0.9900, 0.9999}
    };
    const double t1 = 1.0, t2 = 100.0, t3 = 100000.0;
    puts("Scenario                  h1       h2       EAT (ns)");
    for (unsigned i = 0; i < sizeof cases / sizeof cases[0]; ++i)
        printf("%-25s %7.2f%% %7.2f%% %10.3f\n", cases[i].name,
               cases[i].h1 * 100.0, cases[i].h2 * 100.0,
               avg_access(cases[i].h1, t1, cases[i].h2, t2, t3));
    return 0;
}
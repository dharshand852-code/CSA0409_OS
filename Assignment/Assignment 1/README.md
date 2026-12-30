# CSA04 Operating Systems Assignment 1

**Student:** Dharshan A N  
**Register number:** 192525370

This repository contains the task-wise implementation files and execution evidence for the Operating Systems smart-metro assignment. The completed Word report is kept separately and is not included in this repository.

## Execution environment

The C programs are built and run by GitHub Actions on the Ubuntu 24.04 runner. The workflow prints the exact Ubuntu image, GCC version, and strace version used for each run. Runtime measurements vary by runner load and should be interpreted as observations, not hard guarantees.

## Build and run

Run these commands from the relevant task folder on Ubuntu 24.04 with GCC and (for Task 5 syscall tracing) strace:

```sh
gcc -std=c11 -Wall -Wextra -O2 -DBUFFER_SIZE=64 count_file.c -o count_file
./count_file events.log
strace -c -e trace=read ./count_file events.log

gcc -std=c11 -Wall -Wextra -O2 process_control.c -o process_control
./process_control

gcc -std=c11 -Wall -Wextra -O2 mem_hierarchy.c -o mem_hierarchy
./mem_hierarchy

gcc -std=c11 -Wall -Wextra -O2 system_call_bench.c -o system_call_bench
./system_call_bench
```

Task 5 also builds with `-DBUFFER_SIZE=8` and `-DBUFFER_SIZE=4096` to compare syscall counts.

## Task results

- **Task 5:** The 69-byte fixture has 5 lines. With buffers of 8, 64, and 4096 bytes, the program reports 10, 3, and 2 read calls respectively (including the final EOF read).
- **Task 6:** The program launches three children and reports normal exits 0 and 7, then termination by SIGKILL (signal 9). The parent reaps each child with `waitpid`.
- **Task 9:** The effective-access-time program prints the five sensitivity cases from the report using the stated hit ratios and illustrative access times.
- **Task 10:** The Linux benchmark reports elapsed time for one million ordinary function calls, one million `getpid` syscalls, and one thousand `fork`/`wait` pairs. Values are machine- and load-dependent.
- **Tasks 1–4, 7–8, and 11–12:** The task folders contain short scope notes; their full written analysis is in the separate assignment report.

## Repository note

The assignment sheet requests a repository named `CSA04-192525370-Assignment1` but also provides the existing repository link `CSA0409_OS`. This work is uploaded to the provided existing repository.
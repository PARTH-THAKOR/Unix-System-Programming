# DECS Lab 2: System calls, the unsung heroes

CS744: Design and Engineering of Computing Systems, IIT Bombay, Autumn 2026.
Instructor: Prof. Purushottam (Puru) Kulkarni.

[Course assignments](https://www.cse.iitb.ac.in/~puru/courses/autumn2026/labs.html)

Process creation, execution, waiting, file descriptor redirection, and a simple shell.

- `task1/`: fork, child status, ordered waiting, and reaping children.
- `task2/`: command execution with the exec family.
- `task3/`: dup, dup2, and a simple cat program.
- `task4/`: shell with process execution and redirection.

## Build

Requires a C compiler and a POSIX environment (Linux recommended).

```sh
make
./bin/task4/shell
```

Each source file builds as a separate executable under `bin/taskN/`.
Use `make clean` to remove executables. Some exercises expect input files or
external commands; run them from an appropriate working directory.

## Provenance and verification

Imported from `26M0796.gz` (submission directory `26M0796_lab2`).
The submitted C sources are unchanged. All 12 programs compile with Apple Clang;
two existing compiler warnings remain. Runtime behavior has not been comprehensively tested.

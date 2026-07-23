# Question 2 — Commands and Explanations

## 1. Enter the Question 2 folder

```sh
cd "/Users/apple/Desktop/sga-2/question 2"
```

This changes the current directory to the folder containing the C source file. It ensures the compiler and output paths refer to Question 2 files.

## 2. Compile the C program

```sh
cc -std=c11 -Wall -Wextra question2.c -o question2
```

This compiles `question2.c` using the C11 standard and creates an executable named `question2`. `-Wall` and `-Wextra` enable useful compiler warnings; no warnings or errors were produced.

## 3. Run the process-monitoring program

```sh
./question2 | tee outputs/run_terminal.txt
```

The program created three child processes. Children 0 and 1 exited normally and were reaped; child 2 exceeded the three-second limit, received `SIGTERM`, and was reaped after termination. `tee` displayed the output and saved the same evidence in `outputs/run_terminal.txt`.

## Observed result

The execution created child PIDs 31527, 31528, and 31529. The parent reaped the first two with exit status 0, terminated PID 31529 with signal 15 (`SIGTERM`), and printed `no zombies remain` after reaping every child. Process IDs vary on each run.

## Evidence

The execution screenshot is stored in `screenshots/Screenshot 2026-07-23 at 22.49.13.png`, and the captured terminal output is in `outputs/run_terminal.txt`.

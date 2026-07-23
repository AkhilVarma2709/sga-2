# Question 2 — Process Creation, Waiting, and Signals

`fork()` creates a new child process by duplicating the parent process. The parent receives the child's PID and stores it for supervision, while the child receives `0` and runs its assigned work. This program creates three children: two complete normally and one deliberately remains unresponsive.

The parent monitors each child with `waitpid(child_pid, &status, WNOHANG)`. `WNOHANG` lets the parent check a child's state without blocking the monitoring loop. When `waitpid()` returns a child's PID, the parent reads the exit status and reaps that child; reaping removes its finished process-table entry and prevents a zombie process.

The program installs a `SIGCHLD` handler using `sigaction()`. When any child changes state, the operating system sends `SIGCHLD` to the parent; the handler safely records that a child status changed, while the main loop performs the actual `waitpid()` calls.

The parent records the start time of every child. If a child has not completed after three seconds, the parent calls `kill(child_pid, SIGTERM)`. `SIGTERM` asks the unresponsive child to terminate, and the following `waitpid()` call collects its signal-termination status. Together, `fork()`, `waitpid()`, `sigaction()`, and `kill()` provide controlled process creation, monitoring, timeout handling, and zombie prevention.

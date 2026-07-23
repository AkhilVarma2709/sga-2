# How the process controls work together

`fork()` duplicates the calling process. The parent receives each new child PID and records its start time; the child receives zero and enters the assigned work function. This lets one parent supervise several independent tasks.

The parent calls `waitpid(pid, &status, WNOHANG)` repeatedly. `WNOHANG` lets it inspect every child without blocking the monitoring loop; when a child has exited, `waitpid` collects its exit status and removes its process-table entry, so it cannot remain a zombie.

`SIGCHLD` is installed with `sigaction()` to notify the parent that a child changed state. The signal handler only sets a `sig_atomic_t` flag, keeping it async-signal-safe; reaping occurs in the normal control flow with `waitpid()`.

The program treats a child still running after three seconds as unresponsive and sends `SIGTERM`, which permits cooperative cleanup. If a task ignored that request, the five-second escalation would use `SIGKILL`; the subsequent `waitpid()` is still essential because killing a process alone does not reap it.

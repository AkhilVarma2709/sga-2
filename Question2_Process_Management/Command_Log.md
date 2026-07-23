# Commands executed and observations

## 1. Compile with strict warnings

```sh
cc -std=c11 -Wall -Wextra -Werror process_monitor.c -o process_monitor
```

This compiled the C source using the C11 language standard. The warning flags found no issues, and `-Werror` makes warnings fail the build so that possible defects cannot be ignored.

## 2. Run the monitor and capture its output

```sh
./process_monitor | tee outputs/run_terminal.txt
```

The parent created three children, reaped two normal exits, then sent `SIGTERM` to the deliberately unresponsive third child and reaped it after signal termination. The final line confirms that all child statuses were collected, so no zombie process remains.

See [terminal screenshot](screenshots/question2_terminal.svg) and [captured output](outputs/run_terminal.txt). PIDs vary on every execution.

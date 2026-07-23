# Question 4 — Commands and Explanations

## 1. Enter the Question 4 folder

```sh
cd "/Users/apple/Desktop/sga-2/question 4"
```

This changes the current directory to the Question 4 monitoring-tool folder. The script, log file, report, and output paths are then available by relative name.

## 2. Make the monitoring script executable

```sh
chmod +x monitor_logs.sh
```

This adds execute permission to the Bash monitoring script. It allows the pipeline to be run directly with `./monitor_logs.sh`.

## 3. Start with an empty log file

```sh
: > application.log
```

`:` is a shell command that does nothing; `>` redirects its empty output and truncates the log file. This makes the live monitoring demonstration start without earlier entries.

## 4. Start with an empty error report

```sh
: > outputs/error_report.txt
```

This clears the previous error-only report before the demonstration. It ensures that only errors from the current run are recorded.

## 5. Run the live-monitoring pipeline

```sh
./monitor_logs.sh application.log outputs/error_report.txt | tee outputs/live_terminal.txt
```

The script follows newly appended log lines and displays them in real time. `tee` shows the same live output in the terminal and saves it in `outputs/live_terminal.txt`; `Ctrl + C` was used after the new entries appeared to stop continuous monitoring.

## 6. Append new log entries from a second Terminal

```sh
printf '%s\n' '2026-07-23 09:02:00 INFO new request received' '2026-07-23 09:02:01 ERROR disk space low' '2026-07-23 09:02:02 WARNING cleanup started' '2026-07-23 09:02:03 ERROR cleanup failed' >> application.log
```

This adds four new lines to the monitored log. The monitor displayed all four lines, while only the two lines containing `ERROR` were copied into the separate error report.

## 7. Display the error-only report

```sh
cat outputs/error_report.txt
```

This showed exactly two error entries: `ERROR disk space low` and `ERROR cleanup failed`. It verifies that the filtering pipeline correctly excluded `INFO` and `WARNING` messages from the report.

## Evidence

`screenshots/Screenshot 2026-07-23 at 23.07.01.png` shows the live output. `screenshots/Screenshot 2026-07-23 at 23.07.32.png` shows the error-only report.

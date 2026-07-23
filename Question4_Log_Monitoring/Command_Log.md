# Commands executed and observations

## 1. Make the monitor executable

```sh
chmod +x monitor_logs.sh
```

This permits the Bash monitoring pipeline to be invoked directly. The script itself contains the reusable real-time command pipeline.

## 2. Run a bounded live-log demonstration

```sh
: > outputs/live_errors.txt
(sleep 1; printf '%s\n' '2026-07-23 09:01:00 INFO request accepted' '2026-07-23 09:01:01 ERROR database connection failed' '2026-07-23 09:01:02 WARNING retry scheduled' '2026-07-23 09:01:03 ERROR retry limit exceeded' >> application.log) &
perl -e 'alarm 4; exec @ARGV' ./monitor_logs.sh application.log outputs/live_errors.txt > outputs/live_terminal.txt 2> outputs/monitor_stderr.txt || true
```

The background command appended four entries after monitoring began. The four-second alarm only ends this lab demonstration—production monitoring would continue—while the pipeline displayed all four new lines and copied only the two `ERROR` lines into its report.

## 3. Inspect the error-only report

```sh
cat outputs/live_errors.txt
```

This displayed exactly the two messages containing `ERROR`. It verifies that `grep` filters the copied stream without preventing `tee` from displaying the complete live stream.

## 4. Confirm no unwanted diagnostics were shown

```sh
wc -c < outputs/monitor_stderr.txt
```

The result was `0`, so no monitor diagnostics appeared in the demonstration output. The pipeline explicitly redirects `tail` diagnostics to `/dev/null` to keep normal monitoring concise.

See [terminal screenshot](screenshots/question4_terminal.svg), [live terminal capture](outputs/live_terminal.txt), and [ERROR report](outputs/live_errors.txt).

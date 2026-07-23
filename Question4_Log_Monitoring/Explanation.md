# Pipeline explanation

`tail -n 0 -F application.log` starts at the end of the file and follows new entries, including after log rotation. `-n 0` avoids replaying historical messages, while `-F` is preferable to `-f` for a service log that may be replaced.

The pipe (`|`) streams each new line directly to `tee` rather than storing an intermediate file. `tee` keeps the full live stream visible in the terminal and sends a copy through process substitution to `grep --line-buffered 'ERROR'`; line buffering makes matching errors appear promptly in the report rather than waiting for a large buffer.

`>> "$error_report"` appends new error matches and preserves previous evidence. `2>/dev/null` suppresses expected `tail` warnings (for example, while a log is briefly unavailable during rotation) so the monitoring display contains useful log entries rather than noise; real operational scripts may instead send those diagnostics to a separate administrator log.

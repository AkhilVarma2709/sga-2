# Question 4 — Pipeline Design

The pipeline begins with `tail -n 0 -F application.log`. `-n 0` starts monitoring at the end of the file so historical entries are not repeated, and `-F` keeps following the log even if a service rotates or replaces the file. `2>/dev/null` suppresses routine `tail` diagnostics, keeping the monitoring display focused on actual log lines.

The pipe (`|`) sends each new line immediately from `tail` to `tee`, avoiding an unnecessary temporary file. `tee` displays the complete live stream and sends a second copy through process substitution to `grep --line-buffered 'ERROR'`. Line buffering lets matching error lines be written promptly instead of waiting for a large output buffer.

`grep` selects only lines containing the literal text `ERROR`. `>> "$error_report"` appends those matches to a separate report and preserves earlier error evidence until the report is deliberately cleared. The result is an efficient live display of all entries plus a concise, persistent error-only report.

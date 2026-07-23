#!/usr/bin/env bash
# Usage: ./monitor_logs.sh <log-file> <error-report-file>

set -u
log_file=${1:?"Provide a log file"}
error_report=${2:?"Provide an error report file"}

touch "$error_report"

# tail supplies appended lines; tee displays them and copies them to grep.
# grep's output is appended to the error-only report. tail diagnostics are hidden.
tail -n 0 -F "$log_file" 2>/dev/null |
    tee >(grep --line-buffered 'ERROR' >> "$error_report")

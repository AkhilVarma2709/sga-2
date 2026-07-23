#!/usr/bin/env bash

# Usage: ./monitor_logs.sh <log-file> <error-report-file>

set -u

log_file="$1"
error_report="$2"

touch "$error_report"

# tail follows newly added log lines. tee displays every line and sends a copy
# to grep, which appends only ERROR lines to the separate report.
tail -n 0 -F "$log_file" 2>/dev/null |
    tee >(grep --line-buffered 'ERROR' >> "$error_report")

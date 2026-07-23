# Commands executed and observations

## 1. Make the script executable

```sh
chmod +x duplicate_backup.sh
```

This grants execute permission to the shell script. It allows the solution to be run directly with its `#!/usr/bin/env bash` interpreter line.

## 2. Process the sample submissions

```sh
./duplicate_backup.sh input_submissions backup_unique outputs | tee outputs/run_terminal.txt
```

The script inspected four submissions, detected Carol's content as a duplicate of Alice's, and backed up three unique files. `tee` showed the report on screen while preserving the exact execution output in `outputs/run_terminal.txt`.

## 3. Verify the backup contents

```sh
find backup_unique -type f -print | sort | tee outputs/backup_listing.txt
```

This listed the three files that were physically copied to the backup directory. Sorting makes the verification stable and `tee` records it as evidence.

## 4. Check the separate error log

```sh
wc -c < outputs/errors.log
```

The result was `0`, showing that the demonstration completed without file-operation diagnostics. Errors would still be appended separately to this file if a hash, directory creation, or copy operation failed.

See [terminal screenshot](screenshots/question1_terminal.svg), [captured report](outputs/run_terminal.txt), [full generated report](outputs/report.txt), and [error log](outputs/errors.log).

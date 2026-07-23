# Question 1 — Design Justification

The script uses `find "$source_dir" -type f -print0` to locate only ordinary submission files. The NUL delimiter used by `-print0` works safely with file names that contain spaces, and `read -r -d ''` reads each complete file name without splitting it.

`sha256sum` produces a SHA-256 content hash for every file. The script saves hashes of unique submissions in `hashes.txt`; `grep -Fqx` checks whether the exact hash has already appeared. Matching hashes identify duplicate content, while new hashes cause the file to be copied into `backup_unique` with `cp -p`.

The script uses quoted variable names such as `"$file"` so spaces in paths are handled safely. It uses `>` to create fresh reports and `>>` to append details. `2>>"$error_log"` redirects standard-error messages from `find`, `sha256sum`, `mkdir`, and `cp` to `outputs/errors.log`, keeping error messages separate from the normal report.

The final report gives the number of files processed, duplicates found, and unique files backed up. This meets the required file-handling, reporting, backup, and error-separation requirements.

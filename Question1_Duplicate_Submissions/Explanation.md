# Design justification

`find "$source_dir" -type f -print0` discovers only ordinary files. The NUL delimiter (`-print0`) and `read -d ''` preserve spaces and other unusual characters in file names, unlike a line-based loop.

`sha256sum` produces a content fingerprint; identical fingerprints are treated as duplicate submissions. The temporary manifest stores one hash per unique file, and `grep -Fqx` performs an exact, literal whole-line membership test without interpreting the hash as a regular expression.

Quoted variables such as `"$file"` prevent word splitting and glob expansion. `cp -p` creates a backup while preserving timestamps and permissions, and the relative destination path avoids filename collisions from nested directories.

`2>>"$error_log"` appends standard-error diagnostics from file operations to a separate error file. `> "$output_dir/.summary"` deliberately replaces the temporary report, while `>>` appends decision records. A `trap` removes the temporary hash manifest when the script exits, including after an interruption.

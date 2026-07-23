#!/usr/bin/env bash
# Usage: ./duplicate_backup.sh <submission-directory> <backup-directory> <output-directory>
# A file is considered a duplicate when its SHA-256 content hash was already seen.

set -u

source_dir=${1:?"Provide a submission directory"}
backup_dir=${2:?"Provide a backup directory"}
output_dir=${3:?"Provide an output directory"}

mkdir -p "$backup_dir" "$output_dir"
report_file="$output_dir/report.txt"
error_log="$output_dir/errors.log"
manifest=$(mktemp "$output_dir/.hashes.XXXXXX")
trap 'rm -f "$manifest"' EXIT

: > "$error_log"
processed=0
duplicates=0
backed_up=0

while IFS= read -r -d '' file; do
    processed=$((processed + 1))
    hash=$(sha256sum "$file" 2>>"$error_log" | awk '{print $1}')

    if [ -z "$hash" ]; then
        printf 'Could not hash: %s\n' "$file" >>"$error_log"
        continue
    fi

    if grep -Fqx -- "$hash" "$manifest"; then
        duplicates=$((duplicates + 1))
        printf 'DUPLICATE  %s\n' "$file" >>"$report_file"
    else
        printf '%s\n' "$hash" >>"$manifest"
        relative_path=${file#"$source_dir"/}
        destination="$backup_dir/$relative_path"
        mkdir -p "$(dirname "$destination")" 2>>"$error_log"
        if cp -p -- "$file" "$destination" 2>>"$error_log"; then
            backed_up=$((backed_up + 1))
            printf 'BACKED UP  %s\n' "$file" >>"$report_file"
        else
            printf 'Could not back up: %s\n' "$file" >>"$error_log"
        fi
    fi
done < <(find "$source_dir" -type f -print0 2>>"$error_log")

{
    printf 'Duplicate submission backup report\n'
    printf 'Files processed: %d\n' "$processed"
    printf 'Duplicates found: %d\n' "$duplicates"
    printf 'Unique files backed up: %d\n' "$backed_up"
    printf '\nDetailed decisions:\n'
    # The decision lines were written during processing, before this summary.
} > "$output_dir/.summary"

cat "$report_file" 2>/dev/null >> "$output_dir/.summary"
mv "$output_dir/.summary" "$report_file"
cat "$report_file"

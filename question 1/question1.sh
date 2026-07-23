#!/usr/bin/env bash

# Usage:
# ./question1.sh input_submissions backup_unique outputs

source_dir="$1"
backup_dir="$2"
output_dir="$3"

mkdir -p "$output_dir"

report_file="$output_dir/report.txt"
error_log="$output_dir/errors.log"
hash_file="$output_dir/hashes.txt"
details_file="$output_dir/details.txt"

# Store errors separately and start fresh output files.
: > "$error_log"
: > "$hash_file"
: > "$details_file"

processed=0
duplicates=0
backed_up=0

# Find every regular file. -print0 safely handles filenames with spaces.
while IFS= read -r -d '' file
do
    processed=$((processed + 1))

    # Calculate a SHA-256 hash for duplicate detection.
    hash=$(sha256sum "$file" 2>>"$error_log" | awk '{print $1}')

    if [ -z "$hash" ]
    then
        echo "Could not calculate hash for: $file" >> "$error_log"
        continue
    fi

    # If this hash was seen already, the file is a duplicate.
    if grep -Fqx -- "$hash" "$hash_file"
    then
        duplicates=$((duplicates + 1))
        echo "DUPLICATE: $file" >> "$details_file"
    else
        echo "$hash" >> "$hash_file"

        # Keep the original relative path in the backup.
        relative_file="${file#"$source_dir"/}"
        destination="$backup_dir/$relative_file"

        mkdir -p "$(dirname "$destination")" 2>>"$error_log"

        if cp -p "$file" "$destination" 2>>"$error_log"
        then
            backed_up=$((backed_up + 1))
            echo "BACKED UP: $file" >> "$details_file"
        else
            echo "Backup failed for: $file" >> "$error_log"
        fi
    fi
done < <(find "$source_dir" -type f -print0 2>>"$error_log")

# Create the final report.
{
    echo "Duplicate Submission Backup Report"
    echo "Files processed: $processed"
    echo "Duplicates found: $duplicates"
    echo "Unique files backed up: $backed_up"
    echo
    echo "Details:"
    cat "$details_file"
} > "$report_file"

# Show the report on the terminal.
cat "$report_file"

# Recovering an unsaved critical file in vi

## Mechanisms and their value

| Mechanism | What it preserves | Strength | Limitation |
| --- | --- | --- | --- |
| Swap file (`.filename.swp`) | vi's working copy and edit state | Usually contains unsaved changes after a crash | Can be stale, locked, corrupt, or absent if it was disabled/removed |
| `vi -r file` / `:recover` | Recovery from the matching swap file | vi reconstructs the buffer and may recover almost all edits | Must be verified before overwriting the original |
| Undo history | Changes made in the current vi session | Useful after recovery to remove a bad edit | Normal classic vi undo history does not survive a crash; persistent undo requires explicit Vim configuration |
| Registers | Yanked/deleted text and macros | Can restore a recently copied chunk while the session survives | Usually lost in a crash, so not a reliable crash-recovery source |
| Backup file (`file~`, `.bak`) | Last saved version, if backups were enabled | Safe fallback when swap recovery fails | Does not include unsaved edits made after the last write |
| Vim swap recovery / `:preserve` | On-disk swap written during editing or explicitly preserved | Gives vi/Vim a recovery path after failures | Depends on disk space, permissions, and a usable swap file |

## Recommended recovery strategy

1. **Do not edit or delete anything yet.** Copy the original file and its `.swp`/`.swo`/`.swn` files to a safe directory first. This prevents a mistaken recovery attempt from destroying the best evidence.
2. Locate a matching swap file with `find` and inspect it with `vim -r critical.conf` (or `vi -r critical.conf`). Recover into a buffer, review it carefully, and write it to a new name such as `critical.conf.recovered` rather than replacing production configuration immediately.
3. Compare the recovered candidate with the last known-good file and any backup using `diff -u`. Validate the recovered configuration with the relevant service's configuration test before deployment.
4. If swap recovery fails, restore the newest valid backup as the baseline and reconstruct only the missing edits from version control, change tickets, terminal history, or any available persistent undo file. Remove the swap file only after a verified recovery and successful service validation.

This strategy is most reliable because the swap file is the only normal vi artifact designed to contain unsaved buffer state. Backups provide a trustworthy saved baseline, while undo history and registers are supporting aids rather than crash-proof sources. Saving the recovered buffer under a new name and validating it prevents a second outage caused by overwriting a working configuration with a partial recovery.

## Preventive practice

Use version control for configuration files, keep editor backups and swap files enabled, configure persistent undo in Vim where appropriate, and test configuration changes before reloading a production service. On remote systems, edit a copy and use an atomic, validated replacement rather than changing the live file blindly.

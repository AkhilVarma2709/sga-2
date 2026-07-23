# Question 5 — Recovering an Unsaved vi Configuration File

## Recovery mechanisms

| Mechanism | What it can recover | Reliability and limitation |
| --- | --- | --- |
| Swap file (`.filename.swp`) | The working buffer and often unsaved edits | Best primary source after a crash, but may be stale, corrupt, or missing |
| `vi -r file` / `:recover` | A buffer reconstructed from its swap file | vi/Vim-assisted recovery; the recovered result must be reviewed before replacing the live file |
| Undo history | Recent edits in an active session | Useful only if the editor session survives; classic vi undo normally does not survive a crash |
| Registers | Yanked/deleted text and macros | Can restore copied text in a surviving session, but is not dependable after a crash |
| Backup file (`file~`, `.bak`) | Last saved version | A trustworthy fallback, but it does not include changes made after the last save |
| Auto-recovery / `:preserve` | An on-disk swap written during editing | Helps recovery if the swap file and disk remain usable; depends on correct permissions and space |

## Most reliable recovery strategy

1. **Preserve evidence first.** Do not edit the original file or delete its swap file. Copy the original configuration, matching `.swp`/`.swo` files, and any backup file to a safe recovery directory.
2. **Recover from the swap file.** Run `vim -r critical.conf` (or `vi -r critical.conf`) and write the recovered buffer to a new file such as `critical.conf.recovered`; never overwrite the live configuration before review.
3. **Compare and validate.** Use `diff -u` to review the recovered file against the last saved version. Run the service-specific configuration test, for example `nginx -t`, before installation.
4. **Use backups as the fallback.** If swap recovery fails, restore the newest valid backup as the baseline and reconstruct only missing edits from version control, change records, or persistent undo if it was enabled.
5. **Clean up last.** Remove the swap file only after the recovered configuration is reviewed, validated, and safely installed.

This strategy is most reliable because the swap file is vi's normal on-disk record of unsaved buffer changes, while a backup file supplies a known-good saved baseline. Undo history and registers are supporting aids, not crash-proof recovery mechanisms. Writing a separate recovered file and validating it prevents a partial recovery from causing a second configuration failure.

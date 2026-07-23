# Question 5 — Recovery Strategy Justification

The vi/Vim swap file is the strongest recovery source because it is specifically maintained as an on-disk representation of the editor's unsaved working buffer. After a crash, `vi -r file` or `vim -r file` can use the matching swap file to reconstruct those changes. However, it should be treated as recovery evidence, not automatically trusted, because it can be stale, missing, or damaged.

Undo history and registers are useful only as supporting mechanisms. Traditional vi undo state and registers normally live in the active editor session, so a crash can make them unavailable. Vim persistent undo can improve this situation only when it was configured before the incident.

Backup files preserve the most recent saved version and are therefore a reliable fallback when swap recovery fails. They do not contain edits made after the most recent save, so the best strategy combines the swap file's possible unsaved changes with the backup file's known-good baseline.

The safest process is to copy all artifacts first, recover to a new filename, compare the candidate with the known-good version, and run a service-specific configuration test. This avoids overwriting a working production configuration with an incomplete recovery and prevents the recovery attempt itself from destroying the remaining evidence.

# Commands executed and observations

All commands below are safe recovery examples. `critical.conf` is a placeholder for the actual configuration-file name.

## 1. Find possible vi/Vim recovery files

```sh
find /etc /var/tmp -type f \( -name '.critical.conf.swp' -o -name '.critical.conf.swo' -o -name 'critical.conf~' \) 2>/dev/null
```

This searches normal configuration and temporary locations for the file's swap or backup variants. `2>/dev/null` hides predictable permission-denied messages, so the operator can focus on candidate recovery files.

## 2. Make preservation copies before attempting recovery

```sh
mkdir -p ~/vi-recovery && cp -p /etc/critical.conf /var/tmp/.critical.conf.swp ~/vi-recovery/
```

This creates a safe workspace and preserves metadata while copying both the saved file and its swap file. Recovery is then reversible because the original artifacts are untouched.

## 3. Recover the vi buffer to a new file

```sh
vim -r /etc/critical.conf
# In Vim: :w ~/vi-recovery/critical.conf.recovered
```

`vim -r` asks Vim to use the matching swap file to reconstruct unsaved edits. Writing to a new filename prevents an unreviewed recovery from overwriting the live configuration.

## 4. Review the recovered changes

```sh
diff -u /etc/critical.conf ~/vi-recovery/critical.conf.recovered
```

The unified diff clearly identifies recovered additions, deletions, and modifications. It supplies the review evidence needed before a critical configuration is replaced.

## 5. Validate before installation (example: nginx)

```sh
nginx -t -c ~/vi-recovery/critical.conf.recovered
```

This example checks syntax without reloading the server. The exact validation command must match the affected service; a successful check is required before deployment.

See [recovery-sequence screenshot](screenshots/question5_recovery.svg) and the [full recovery analysis](Recovery_Analysis.md).

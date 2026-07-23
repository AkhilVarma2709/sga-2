# Question 5 — Commands and Explanations

## 1. Enter the Question 5 folder

```sh
cd "/Users/apple/Desktop/sga-2/question 5"
```

This moves to the folder containing the vi recovery analysis. Question 5 is a recovery-strategy evaluation, so no C program or shell script is required.

## 2. Display the recovery evaluation and save evidence

```sh
cat Recovery_Analysis.md | tee outputs/recovery_analysis_output.txt
```

This displays the mechanism comparison and recommended recovery strategy while saving the same text in `outputs/recovery_analysis_output.txt`. A screenshot of this command provides evidence of the completed Question 5 analysis.

## 3. Example: locate recovery artifacts safely

```sh
find /etc /var/tmp -type f \( -name '.critical.conf.swp' -o -name '.critical.conf.swo' -o -name 'critical.conf~' \) 2>/dev/null
```

This is a safe read-only example for locating a configuration file's vi/Vim swap or backup files. `2>/dev/null` hides expected permission-denied messages so the administrator can focus on candidate recovery artifacts.

## 4. Example: recover to a new file, not the live file

```sh
vim -r /etc/critical.conf
# In Vim: :w ~/vi-recovery/critical.conf.recovered
```

`vim -r` asks Vim to reconstruct the buffer from a matching swap file. Writing to a new filename preserves the original configuration until the recovered contents have been checked and validated.

## 5. Example: compare before deployment

```sh
diff -u /etc/critical.conf ~/vi-recovery/critical.conf.recovered
```

This shows exactly what the recovery changed. The administrator should validate the candidate with the relevant service before replacing a production configuration file.

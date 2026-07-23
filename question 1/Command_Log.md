# Question 1 — Commands and Explanations

## 1. Enter the Question 1 folder

```sh
cd "/Users/apple/Desktop/sga-2/question 1"
```

This changes the current directory to the Question 1 submission folder. All relative paths in the following commands refer to this folder.

## 2. Rename the saved script

```sh
mv question1.sh.save question1.sh
```

This renamed the script to the intended `.sh` filename. The `mv` command preserves the script content while changing its name.

## 3. Make the script executable

```sh
chmod +x question1.sh
```

This adds execute permission to the shell script. It allows the script to run directly with `./question1.sh`.

## 4. Create Alice's submission

```sh
printf 'Operating Systems assignment submitted by Alice.\n' > input_submissions/alice_assignment.txt
```

This creates Alice's text file in the input directory. The `>` operator creates or replaces the file with the specified content.

## 5. Create Bob's submission

```sh
printf 'Operating Systems assignment submitted by Bob.\n' > input_submissions/bob_assignment.txt
```

This creates a unique submission for Bob. Its content produces a different SHA-256 hash from Alice's submission.

## 6. Create Carol's duplicate submission

```sh
printf 'Operating Systems assignment submitted by Alice.\n' > input_submissions/carol_assignment.txt
```

This creates Carol's file with exactly the same content as Alice's file. The script should identify it as a duplicate by comparing the hashes.

## 7. Create Diana's submission

```sh
printf 'Operating Systems assignment submitted by Diana.\n' > input_submissions/diana_assignment.txt
```

This creates another unique submission. It gives the test a total of four input files: three unique files and one duplicate.

## 8. Run the duplicate-detection and backup script

```sh
./question1.sh input_submissions backup_unique outputs | tee outputs/run_terminal.txt
```

The script scans the input files, detects duplicate content, copies only unique files to `backup_unique`, and creates a report in `outputs`. The pipe sends the displayed report to `tee`, which also saves the terminal output in `outputs/run_terminal.txt`.

**Observed output:** 4 files were processed, 1 duplicate was found, and 3 unique files were backed up. Carol's file was detected as a duplicate of Alice's content.

## 9. List the backup files

```sh
find backup_unique -type f -print | sort | tee outputs/backup_listing.txt
```

`find` lists regular files in the backup directory and `sort` puts them in a stable order. The command confirmed that Alice, Bob, and Diana were backed up, while Carol was excluded as a duplicate.

## 10. Display the generated report

```sh
cat outputs/report.txt
```

This displays the report created by the script. The report records the totals and identifies which files were backed up or detected as duplicates.

## 11. Check the error log

```sh
wc -c < outputs/errors.log
```

This counts the number of bytes in the separate error log. The observed result was `0`, which means the execution had no recorded errors.

## Evidence

The terminal execution screenshot is stored in `screenshots/Screenshot 2026-07-23 at 22.34.48.png`. The report, error log, backup listing, and captured terminal output are stored in the `outputs/` folder.

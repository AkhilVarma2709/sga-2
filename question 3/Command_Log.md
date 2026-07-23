# Question 3 — Commands and Explanations

## 1. Enter the Question 3 folder

```sh
cd "/Users/apple/Desktop/sga-2/question 3"
```

This changes the current directory to the Question 3 folder. The source file, executable, database, and output paths are then resolved correctly.

## 2. Compile the system-call program

```sh
cc -std=c11 -Wall -Wextra question3.c -o question3
```

This compiles the C11 source file and creates the executable `question3`. The compiler produced no warnings or errors, confirming that the source was accepted.

## 3. Create, update, and retrieve employee records

```sh
./question3 | tee outputs/run_terminal.txt
```

The program created `employee_records.dat`, wrote three records, updated only record 101, and directly retrieved record 102. `tee` displayed the output and stored the same execution evidence in `outputs/run_terminal.txt`.

**Observed output:** Bilal's record changed from salary 65000 to 72000, while Chen's record was retrieved directly with salary 60000. This demonstrates an update without rewriting the whole file.

## 4. Verify the database file

```sh
ls -l employee_records.dat | tee outputs/database_details.txt
```

This confirms that the employee-record database file was created. The observed file had owner read/write permissions and a size of 168 bytes, representing three fixed-size records on this system.

## Evidence

The terminal screenshot is stored in `screenshots/Screenshot 2026-07-23 at 22.54.11.png`. Captured program output and database details are stored in the `outputs/` folder.

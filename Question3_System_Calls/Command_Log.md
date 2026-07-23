# Commands executed and observations

## 1. Compile the system-call program

```sh
cc -std=c11 -Wall -Wextra -Werror employee_records.c -o employee_records
```

This built the program with strict compiler diagnostics. A clean compilation confirms that the POSIX API declarations and fixed-record logic were accepted by the compiler.

## 2. Create, update, and retrieve records

```sh
./employee_records | tee outputs/run_terminal.txt
```

The program created a database with three records, overwrote only Bilal's record at its calculated offset, and directly retrieved Chen's record. The displayed values show that random access worked without rewriting or scanning the whole file.

## 3. Verify the database file was created

```sh
ls -l employee_records.dat | tee outputs/database_details.txt
```

This confirmed that the record file exists with the requested owner read/write permissions. Its 168-byte size is three fixed-size records of 56 bytes each on this platform.

See [terminal screenshot](screenshots/question3_terminal.svg), [captured output](outputs/run_terminal.txt), and [file details](outputs/database_details.txt).

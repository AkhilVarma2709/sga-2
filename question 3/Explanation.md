# Question 3 — Linux System-Call Design

`open()` creates `employee_records.dat` and returns a file descriptor. The flags `O_CREAT | O_TRUNC | O_RDWR` create the file if necessary, start with an empty file for a repeatable demonstration, and allow both reading and writing. Permission mode `0640` gives the owner read/write access and the group read access.

The program uses `write()` through the `write_all()` helper to store three fixed-size `struct employee` records. The helper repeats the system call if a partial write occurs. Fixed-size records make it possible to calculate an employee's location using `(employee_id - FIRST_EMPLOYEE_ID) * sizeof(struct employee)`.

`lseek()` moves the file offset directly to the calculated record location. The program seeks to record 101 and calls `write()` to overwrite only that record; it then seeks directly to record 102 and uses `read()` through `read_all()` to retrieve it without scanning earlier records.

Finally, `close()` releases the file descriptor and reports any close-time error. Together, `open()`, `write()`, `lseek()`, `read()`, and `close()` provide low-level file creation, storage, random access, update, retrieval, and cleanup without using high-level file-stream functions such as `fopen()` or `fread()`.

This binary fixed-record design is appropriate for a controlled lab utility. A production system would also define a portable file format, validate fields, and use locking when multiple processes could update the database.

# System-call design

`open()` creates the binary database with owner read/write permission and returns a file descriptor. `O_RDWR` allows the same descriptor to read and modify records; `O_TRUNC` makes this demonstration deterministic by starting with an empty file.

Each `write()` transfers one fixed-size `struct employee` to the file. The helper loops handle partial writes, which are possible at the system-call level. Fixed-size records make the byte position for an ID predictable: `(id - FIRST_ID) * sizeof(struct employee)`.

`lseek()` moves the file offset directly to a record, so updating ID 101 overwrites only that record and retrieving ID 102 does not scan earlier records. `read()` fills a record from the current offset, and `close()` releases the file descriptor and reports any close-time error.

This is a compact binary-file design appropriate to a controlled local utility. A production portable format would define byte order, field encoding, validation, locking, and an index rather than serializing a C structure directly.

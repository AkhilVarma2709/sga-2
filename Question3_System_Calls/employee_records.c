/* Fixed-size employee records managed with POSIX system calls. */
#define _XOPEN_SOURCE 700

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define DATABASE "employee_records.dat"
#define FIRST_ID 100

struct employee {
    int id;
    char name[24];
    char department[24];
    int salary;
};

static int write_exact(int fd, const void *buffer, size_t bytes) {
    const char *cursor = buffer;
    while (bytes > 0) {
        ssize_t count = write(fd, cursor, bytes);
        if (count <= 0) return -1;
        cursor += count;
        bytes -= (size_t)count;
    }
    return 0;
}

static int read_exact(int fd, void *buffer, size_t bytes) {
    char *cursor = buffer;
    while (bytes > 0) {
        ssize_t count = read(fd, cursor, bytes);
        if (count <= 0) return -1;
        cursor += count;
        bytes -= (size_t)count;
    }
    return 0;
}

static off_t record_offset(int id) {
    return (off_t)(id - FIRST_ID) * (off_t)sizeof(struct employee);
}

static void show(const char *label, const struct employee *employee) {
    dprintf(STDOUT_FILENO, "%s: ID=%d, name=%s, department=%s, salary=%d\n",
            label, employee->id, employee->name, employee->department,
            employee->salary);
}

int main(void) {
    struct employee original[] = {
        {100, "Asha", "Engineering", 70000},
        {101, "Bilal", "Finance", 65000},
        {102, "Chen", "Support", 60000}
    };
    struct employee changed = {101, "Bilal Khan", "Finance", 72000};
    struct employee fetched;
    int fd = open(DATABASE, O_CREAT | O_TRUNC | O_RDWR, 0640);
    if (fd == -1) { perror("open"); return EXIT_FAILURE; }

    for (size_t i = 0; i < sizeof(original) / sizeof(original[0]); ++i) {
        if (write_exact(fd, &original[i], sizeof original[i]) == -1) {
            perror("write"); close(fd); return EXIT_FAILURE;
        }
    }
    dprintf(STDOUT_FILENO, "Created %s and wrote 3 fixed-size records.\n", DATABASE);

    if (lseek(fd, record_offset(changed.id), SEEK_SET) == (off_t)-1 ||
        write_exact(fd, &changed, sizeof changed) == -1) {
        perror("lseek/write update"); close(fd); return EXIT_FAILURE;
    }
    show("Updated only record 101", &changed);

    if (lseek(fd, record_offset(102), SEEK_SET) == (off_t)-1 ||
        read_exact(fd, &fetched, sizeof fetched) == -1) {
        perror("lseek/read retrieval"); close(fd); return EXIT_FAILURE;
    }
    show("Retrieved record 102 directly", &fetched);

    if (close(fd) == -1) { perror("close"); return EXIT_FAILURE; }
    dprintf(STDOUT_FILENO, "Closed file descriptor successfully.\n");
    return EXIT_SUCCESS;
}

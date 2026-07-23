#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

#define DATABASE_FILE "employee_records.dat"
#define FIRST_EMPLOYEE_ID 100

struct employee {
    int id;
    char name[24];
    char department[24];
    int salary;
};

static int write_all(int file_descriptor, const void *buffer, size_t bytes)
{
    const char *position = buffer;

    while (bytes > 0) {
        ssize_t written = write(file_descriptor, position, bytes);
        if (written <= 0) {
            return -1;
        }
        position += written;
        bytes -= (size_t)written;
    }

    return 0;
}

static int read_all(int file_descriptor, void *buffer, size_t bytes)
{
    char *position = buffer;

    while (bytes > 0) {
        ssize_t read_bytes = read(file_descriptor, position, bytes);
        if (read_bytes <= 0) {
            return -1;
        }
        position += read_bytes;
        bytes -= (size_t)read_bytes;
    }

    return 0;
}

static off_t employee_offset(int employee_id)
{
    return (off_t)(employee_id - FIRST_EMPLOYEE_ID) *
           (off_t)sizeof(struct employee);
}

static void display_employee(const char *message, const struct employee *record)
{
    dprintf(STDOUT_FILENO,
            "%s: ID=%d, Name=%s, Department=%s, Salary=%d\n",
            message, record->id, record->name, record->department,
            record->salary);
}

int main(void)
{
    struct employee employees[] = {
        {100, "Asha", "Engineering", 70000},
        {101, "Bilal", "Finance", 65000},
        {102, "Chen", "Support", 60000}
    };
    struct employee updated_employee =
        {101, "Bilal Khan", "Finance", 72000};
    struct employee retrieved_employee;

    int file_descriptor = open(DATABASE_FILE,
                               O_CREAT | O_TRUNC | O_RDWR,
                               0640);

    if (file_descriptor == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < 3; i++) {
        if (write_all(file_descriptor, &employees[i],
                      sizeof(struct employee)) == -1) {
            perror("write");
            close(file_descriptor);
            return EXIT_FAILURE;
        }
    }

    dprintf(STDOUT_FILENO,
            "Created employee_records.dat and wrote 3 employee records.\n");

    if (lseek(file_descriptor, employee_offset(updated_employee.id), SEEK_SET)
            == (off_t)-1 ||
        write_all(file_descriptor, &updated_employee,
                  sizeof(struct employee)) == -1) {
        perror("lseek/write update");
        close(file_descriptor);
        return EXIT_FAILURE;
    }

    display_employee("Updated record 101", &updated_employee);

    if (lseek(file_descriptor, employee_offset(102), SEEK_SET) == (off_t)-1 ||
        read_all(file_descriptor, &retrieved_employee,
                 sizeof(struct employee)) == -1) {
        perror("lseek/read retrieval");
        close(file_descriptor);
        return EXIT_FAILURE;
    }

    display_employee("Retrieved record 102", &retrieved_employee);

    if (close(file_descriptor) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    dprintf(STDOUT_FILENO, "Closed the file successfully.\n");
    return EXIT_SUCCESS;
}

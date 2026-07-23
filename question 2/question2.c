#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

#define CHILD_COUNT 3
#define TIMEOUT_SECONDS 3

static volatile sig_atomic_t child_status_changed = 0;

static void handle_sigchld(int signal_number)
{
    (void)signal_number;
    child_status_changed = 1;
}

static void child_work(int child_number)
{
    if (child_number == 0) {
        printf("Child 0: completed normal work\n");
        _exit(EXIT_SUCCESS);
    }

    if (child_number == 1) {
        sleep(1);
        printf("Child 1: completed normal work\n");
        _exit(EXIT_SUCCESS);
    }

    printf("Child 2: simulating an unresponsive process\n");
    while (1) {
        sleep(1);
    }
}

int main(void)
{
    pid_t child_pids[CHILD_COUNT];
    time_t start_time[CHILD_COUNT];
    int finished[CHILD_COUNT] = {0};
    int signal_sent[CHILD_COUNT] = {0};
    int remaining = CHILD_COUNT;
    struct sigaction action;

    setbuf(stdout, NULL);

    action.sa_handler = handle_sigchld;
    action.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigemptyset(&action.sa_mask);

    if (sigaction(SIGCHLD, &action, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < CHILD_COUNT; i++) {
        child_pids[i] = fork();

        if (child_pids[i] == -1) {
            perror("fork");
            return EXIT_FAILURE;
        }

        if (child_pids[i] == 0) {
            child_work(i);
        }

        start_time[i] = time(NULL);
        printf("Parent: created child %d with PID %ld\n",
               i, (long)child_pids[i]);
    }

    while (remaining > 0) {
        if (child_status_changed) {
            child_status_changed = 0;
        }

        for (int i = 0; i < CHILD_COUNT; i++) {
            int status;
            pid_t result;
            time_t now;

            if (finished[i]) {
                continue;
            }

            result = waitpid(child_pids[i], &status, WNOHANG);

            if (result == child_pids[i]) {
                finished[i] = 1;
                remaining--;

                if (WIFEXITED(status)) {
                    printf("Parent: reaped PID %ld, exit status %d\n",
                           (long)result, WEXITSTATUS(status));
                } else if (WIFSIGNALED(status)) {
                    printf("Parent: reaped PID %ld, terminated by signal %d\n",
                           (long)result, WTERMSIG(status));
                }
                continue;
            }

            if (result == -1 && errno != ECHILD) {
                perror("waitpid");
            }

            now = time(NULL);
            if (!signal_sent[i] &&
                difftime(now, start_time[i]) >= TIMEOUT_SECONDS) {
                if (kill(child_pids[i], SIGTERM) == -1) {
                    perror("kill");
                } else {
                    printf("Parent: child PID %ld exceeded %d seconds; sent SIGTERM\n",
                           (long)child_pids[i], TIMEOUT_SECONDS);
                }
                signal_sent[i] = 1;
            }
        }

        sleep(1);
    }

    printf("Parent: all children were reaped; no zombies remain\n");
    return EXIT_SUCCESS;
}

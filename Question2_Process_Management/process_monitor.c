/* Demonstrates parent/child supervision with fork, waitpid, and signals. */
#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

enum { CHILDREN = 3, SOFT_TIMEOUT = 3, HARD_TIMEOUT = 5 };

struct child_state {
    pid_t pid;
    time_t started;
    int finished;
    int termination_sent;
};

static volatile sig_atomic_t child_changed = 0;

static void on_sigchld(int signal_number) {
    (void)signal_number;
    child_changed = 1;               /* waitpid is done safely in the main loop. */
}

static void child_work(int number) {
    if (number == 0) {
        puts("child 0: completed normal work");
        _exit(EXIT_SUCCESS);
    }
    if (number == 1) {
        sleep(1);
        puts("child 1: completed normal work");
        _exit(EXIT_SUCCESS);
    }

    puts("child 2: simulating an unresponsive task");
    for (;;) sleep(1);               /* Parent will terminate this child. */
}

int main(void) {
    struct sigaction action = {0};
    struct child_state children[CHILDREN] = {0};
    int remaining = CHILDREN;

    action.sa_handler = on_sigchld;
    action.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGCHLD, &action, NULL) == -1) {
        perror("sigaction");
        return EXIT_FAILURE;
    }

    setbuf(stdout, NULL);
    for (int i = 0; i < CHILDREN; ++i) {
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            return EXIT_FAILURE;
        }
        if (pid == 0) child_work(i);
        children[i].pid = pid;
        children[i].started = time(NULL);
        printf("parent: created child %d (PID %ld)\n", i, (long)pid);
    }

    while (remaining > 0) {
        time_t now = time(NULL);
        for (int i = 0; i < CHILDREN; ++i) {
            int status;
            pid_t result;

            if (children[i].finished) continue;
            result = waitpid(children[i].pid, &status, WNOHANG);
            if (result == children[i].pid) {
                children[i].finished = 1;
                --remaining;
                if (WIFEXITED(status))
                    printf("parent: reaped PID %ld, exit status %d\n",
                           (long)result, WEXITSTATUS(status));
                else if (WIFSIGNALED(status))
                    printf("parent: reaped PID %ld, killed by signal %d\n",
                           (long)result, WTERMSIG(status));
                continue;
            }
            if (result == -1 && errno != ECHILD) perror("waitpid");

            double elapsed = difftime(now, children[i].started);
            if (!children[i].termination_sent && elapsed >= SOFT_TIMEOUT) {
                if (kill(children[i].pid, SIGTERM) == -1) perror("kill SIGTERM");
                else printf("parent: PID %ld exceeded %d s; sent SIGTERM\n",
                            (long)children[i].pid, SOFT_TIMEOUT);
                children[i].termination_sent = 1;
            } else if (children[i].termination_sent && elapsed >= HARD_TIMEOUT) {
                if (kill(children[i].pid, SIGKILL) == -1) perror("kill SIGKILL");
                else printf("parent: PID %ld ignored SIGTERM; sent SIGKILL\n",
                            (long)children[i].pid);
            }
        }
        child_changed = 0;
        sleep(1);
    }

    puts("parent: all children were reaped; no zombies remain");
    return EXIT_SUCCESS;
}

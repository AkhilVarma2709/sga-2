# Question 2 — Child Process Monitoring

This folder contains the C source program, compiled executable, terminal output, screenshot evidence, command log, and process-management explanation.

Run the program from this folder:

```sh
cc -std=c11 -Wall -Wextra question2.c -o question2
./question2
```

Expected behaviour: two normal child exits, one timed-out child terminated with `SIGTERM`, and all children reaped without zombies.

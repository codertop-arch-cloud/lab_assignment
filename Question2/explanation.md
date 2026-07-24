**Commands used:**
`gcc process_monitor.c -o process_monitor`
`./process_monitor`

**What I did and observed:**
I used `fork()` to create a child process. The child process just sleeps to simulate being unresponsive. In the parent, I used `waitpid()` with the `WNOHANG` option after waiting for a few seconds. I noticed that since `WNOHANG` doesn't block, it returns 0 because the child is still asleep. Once I saw that, I used `kill()` with `SIGKILL` to force the child to terminate. To prevent zombies, I added a signal handler for `SIGCHLD` at the start of the program that automatically cleans up child processes in the background.

# Question 2 Explanation

**Command Executed:** `gcc process_monitor.c -o process_monitor && ./process_monitor`

**Observation:**
The parent process successfully forked a child process. The child was programmed to sleep for 10 seconds (simulating an unresponsive state). The parent waited for 4 seconds, used `waitpid()` with `WNOHANG` to check the child's status, detected that it was still running (unresponsive), and subsequently sent a `SIGKILL` to terminate it. The `SIGCHLD` signal handler successfully reaped the terminated process in the background.

**Explanation of Mechanisms:**
- **Process Creation (`fork()`):** Used to clone the parent server process into a child process capable of handling a specific task/request independently.
- **Monitoring (`waitpid()`):** The parent uses `waitpid()` with the `WNOHANG` flag. This allows the parent to check if the child has finished without blocking. If it returns 0, the child is still executing.
- **Signal Handling (`kill()`):** Once the parent determines the child has exceeded its time limit, it uses `kill(pid, SIGKILL)` to forcibly terminate the child process to free up server resources.
- **Preventing Zombies (`sigaction` / `SIGCHLD`):** When a child is terminated (whether normally or via `kill`), it sends a `SIGCHLD` signal to the parent. We registered an asynchronous signal handler (`handle_sigchld`) that continuously calls `waitpid(-1, NULL, WNOHANG)` to reap any dead child processes, fully removing them from the process table and preventing them from becoming zombie processes.

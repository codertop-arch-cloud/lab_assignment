#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

// Signal handler to prevent zombie processes
// WNOHANG allows it to reap all finished children without blocking
void handle_sigchld(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    // 1. Setup signal handler for SIGCHLD to prevent zombie processes
    struct sigaction sa;
    sa.sa_handler = &handle_sigchld;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    
    if (sigaction(SIGCHLD, &sa, 0) == -1) {
        perror("sigaction failed");
        exit(1);
    }

    // 2. Create child process using fork()
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    } else if (pid == 0) {
        // --- CHILD PROCESS ---
        printf("Child process (PID: %d) executing web request...\n", getpid());
        
        // Simulating a task that takes too long (becomes unresponsive)
        sleep(10); 
        
        printf("Child process (PID: %d) completed normally.\n", getpid());
        exit(0);
    } else {
        // --- PARENT PROCESS (Web Server) ---
        printf("Parent process (PID: %d) monitoring child (PID: %d)...\n", getpid(), pid);
        
        // 3. Monitor execution - Give the child 4 seconds to complete
        sleep(4); 
        
        // Check if the child is still running
        int status;
        pid_t result = waitpid(pid, &status, WNOHANG);
        
        if (result == 0) {
            // Child is still running after timeout, meaning it is unresponsive
            printf("Timeout! Child %d is unresponsive.\n", pid);
            
            // 4. Terminate unresponsive child process using SIGKILL
            printf("Terminating child %d with SIGKILL...\n", pid);
            kill(pid, SIGKILL);
        } else if (result == pid) {
            printf("Child %d completed successfully within the time limit.\n", pid);
        }
        
        // Parent continues execution
        printf("Parent process continuing standard operations...\n");
        sleep(2);
    }
    
    return 0;
}

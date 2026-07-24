#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

void sigchld_handler(int sig) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main() {
    struct sigaction sa;
    sa.sa_handler = &sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa, 0);

    pid_t pid = fork();

    if (pid < 0) {
        exit(1);
    } else if (pid == 0) {
        printf("Child process running with PID %d\n", getpid());
        sleep(8); // simulate frozen process
        exit(0);
    } else {
        printf("Parent monitoring child %d\n", pid);
        
        sleep(3); // wait a bit before checking
        
        int status;
        if (waitpid(pid, &status, WNOHANG) == 0) {
            printf("Child %d took too long. Killing it now.\n", pid);
            kill(pid, SIGKILL);
        } else {
            printf("Child finished fine.\n");
        }
        
        sleep(1);
    }
    
    return 0;
}

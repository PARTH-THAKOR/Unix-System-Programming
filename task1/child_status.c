#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    int child_pid = fork();
    int wstatus;

    if (child_pid != 0)
    {
        printf("Parent Process %d , child PID: %d\n", getpid(), child_pid);
        waitpid(child_pid, &wstatus, 0);
        printf("Child process has terminated.\n");
        printf("Child process Exit Status = %d\n", WEXITSTATUS(wstatus));
    }
    else
    {
        printf("Child process %d , parent PID: %d\n", getpid(), getppid());
        exit(10);
    }

    return 0;
}
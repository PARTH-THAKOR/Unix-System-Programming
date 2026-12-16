#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int child_pid = fork();

    if (child_pid != 0)
    {
        printf("Parent Process %d , child PID: %d\n", getpid(), child_pid);
        waitpid(child_pid, NULL, 0);
        printf("Child process %d has finished\n", child_pid);
    }
    else
    {
        printf("Child process %d , parent PID: %d\n", getpid(), getppid());
        sleep(2);
    }

    return 0;
}
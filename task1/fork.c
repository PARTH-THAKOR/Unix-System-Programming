#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main()
{
    int child_pid = fork();

    if (child_pid != 0)
    {
        printf("Parent Process %d , child PID: %d\n", getpid(), child_pid);
    }
    else
    {
        printf("Child process %d , parent PID: %d\n", getpid(), getppid());
    }

    return 0;
}
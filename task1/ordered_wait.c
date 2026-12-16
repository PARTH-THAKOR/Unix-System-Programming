#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main()
{
    int child_pid1 = fork();

    if (child_pid1 != 0)
    {
        int child_pid2 = fork();

        if (child_pid2 != 0)
        {
            int wstatus1;
            int wstatus2;
            waitpid(child_pid1, &wstatus1, 0);
            printf("First Child process has terminated.\n");
            printf("First Child process Exit Status = %d\n\n", WEXITSTATUS(wstatus1));
            waitpid(child_pid2, &wstatus2, 0);
            printf("Second Child process has terminated.\n");
            printf("Second Child process Exit Status = %d\n", WEXITSTATUS(wstatus2));
        }
        else
        {
            printf("Second child process %d , parent PID: %d\n\n", getpid(), getppid());
            sleep(2);
            exit(64);
        }
    }
    else
    {
        printf("First child process %d , parent PID: %d\n", getpid(), getppid());
        sleep(5);
        exit(160);
    }

    return 0;
}
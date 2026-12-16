#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

int main(int argc, char **argv)
{

    int pid = fork();

    if (pid == 0)
    {
        printf("Child PID: %d\n", getpid());

        if (argc > 1)
            execvp(argv[1], &argv[1]);

        perror("Execution Failed");
        printf("Child process terminated.\n");
        exit(101);
    }
    else if (pid > 0)
    {
        printf("Parent PID: %d\n", getpid());

        int status;
        waitpid(pid, &status, 0);
        if (WEXITSTATUS(status) != 101)
        {
            printf("Child process completed successfully.\n");
        }
    }
    else
    {
        printf("Child Not Created\n");
    }

    return 0;
}
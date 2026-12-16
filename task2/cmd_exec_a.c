#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>

int main()
{

    printf("cmd_exec PID: %d\n", getpid());
    execlp("ls", "ls", "-l", NULL);
    printf("execution failed");
    return 0;
}
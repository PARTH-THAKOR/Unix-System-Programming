#include <unistd.h>
#include <sys/types.h>
#include <stdio.h>

int main(int argc, char **argv)
{

    printf("cmd_exec PID: %d\n", getpid());
    execvp(argv[1], &argv[1]);
    perror("Execution Failed");
    return 0;
}
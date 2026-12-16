#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(int argc, char **argv)
{
    int pid = fork();

    if (pid == 0)
    {
        int fd1 = -1;

        if (argc > 1)
            fd1 = open(argv[1], O_RDONLY, 0777);
        else
            fd1 = dup(STDIN_FILENO);

        int fd2 = dup(STDOUT_FILENO);

        char buffer[1];
        int bytes;
        if (fd1 != -1 && fd2 != -1)
        {
            while ((bytes = read(fd1, buffer, sizeof(buffer))) > 0)
            {
                write(fd2, buffer, bytes);
                if (argc == 1 && buffer[0] == '\n')
                    break;
            }
        }
        else
        {
            perror("Error");
        }

        if (fd1 != -1)
            close(fd1);
        if (fd2 != -1)
            close(fd2);
        exit(0);
    }
    else if (pid > 0)
    {
        waitpid(pid, NULL, 0);
    }

    return 0;
}
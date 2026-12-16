#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

int main()
{
    int fd = open("dup2.txt", O_RDWR | O_CREAT | O_TRUNC, 0777);

    if (fd != -1)
    {
        int new_fd = dup2(fd, STDOUT_FILENO);
        close(fd);

        if (new_fd != -1)
            printf("Hi there, Welcome to cs744.");
        else
            perror("Error");
    }
    else
        perror("Error");

    return 0;
}
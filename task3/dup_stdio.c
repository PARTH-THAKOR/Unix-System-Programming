#include <unistd.h>
#include <stdio.h>

int main()
{
    int fd1 = dup(STDIN_FILENO);
    int fd2 = dup(STDOUT_FILENO);

    char buffer[100];
    int bytes = 0;
    if (fd1 != -1 && fd2 != -1)
    {
        while ((bytes = read(fd1, buffer, sizeof(buffer))) > 0)
            write(fd2, buffer, bytes);
    }
    else
    {
        perror("Error");
    }

    if (fd1 != -1)
        close(fd1);
    if (fd2 != -1)
        close(fd2);

    return 0;
}
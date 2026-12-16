#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64

char **tokenize(char *line)
{
    char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
    char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));

    int i, tokenIndex = 0, tokenNo = 0;

    for (i = 0; i < strlen(line); i++)
    {
        char ch = line[i];

        if (ch == ' ' || ch == '\t' || ch == '\n')
        {
            token[tokenIndex] = '\0';

            if (tokenIndex != 0)
            {
                tokens[tokenNo] = (char *)malloc(MAX_TOKEN_SIZE);
                strcpy(tokens[tokenNo], token);
                tokenNo++;
                tokenIndex = 0;
            }
        }
        else
        {
            token[tokenIndex++] = ch;
        }
    }

    free(token);
    tokens[tokenNo] = NULL;

    return tokens;
}

int execute(char **tokens, int background)
{
    int pid = fork();
    if (pid == 0)
    {
        for (int i = 0; tokens[i] != NULL; i++)
        {
            if (strcmp(tokens[i], "<") == 0)
            {
                int input = open(tokens[i + 1], O_RDONLY);
                if (input != -1)
                {
                    dup2(input, STDIN_FILENO);
                    close(input);
                    tokens[i] = NULL;
                    tokens[i + 1] = NULL;
                }
                else
                {
                    perror("file");
                    exit(1);
                }
            }
            else if (strcmp(tokens[i], ">") == 0)
            {
                int output = open(tokens[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0777);
                if (output != -1)
                {
                    dup2(output, STDOUT_FILENO);
                    close(output);
                    tokens[i] = NULL;
                    tokens[i + 1] = NULL;
                }
                else
                {
                    perror("file");
                    exit(1);
                }
            }
        }
        execvp(tokens[0], tokens);
        perror(tokens[0]);
        exit(1);
    }
    else if (pid < 0)
    {
        perror("Fork");
    }
    else
    {
        if (!background)
        {
            int status;
            waitpid(pid, &status, 0);
            return status;
        }
        else
        {
            printf("Bckground Process %d started\n", pid);
        }
    }
    return -1;
}

int main()
{
    char line[MAX_INPUT_SIZE];
    char **tokens;
    int i;

    while (1)
    {

        int background_process_pid;

        while ((background_process_pid = waitpid(-1, NULL, WNOHANG)) > 0)
        {
            printf("Background Process %d finished\n", background_process_pid);
        }

        printf("shell> ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        tokens = tokenize(line);

        int token_count = 0;
        while (tokens[token_count] != NULL)
        {
            token_count++;
        }

        if (tokens[0] == NULL)
        {
            free(tokens);
            continue;
        }

        if (strcmp(tokens[0], "exit") == 0)
        {
            for (i = 0; i < token_count; i++)
                free(tokens[i]);
            free(tokens);
            break;
        }

        int index = 0;
        char **start = tokens;
        int failed = 0;
        while (tokens[index] != NULL)
        {
            if (strcmp(tokens[index], "&&") == 0)
            {
                int background = 0;
                if (index != 0)
                {
                    if (strcmp(tokens[index - 1], "&") == 0)
                    {
                        free(tokens[index - 1]);
                        tokens[index - 1] = NULL;
                        background = 1;
                    }
                }
                free(tokens[index]);
                tokens[index] = NULL;

                int status = execute(start, background);

                if (background)
                {
                    start = &tokens[index + 1];
                }
                else if (status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 0)
                {
                    start = &tokens[index + 1];
                }
                else
                {
                    failed = 1;
                    break;
                }
            }
            index++;
        }

        int background = 0;
        if (strcmp(tokens[token_count - 1], "&") == 0)
        {
            free(tokens[token_count - 1]);
            tokens[token_count - 1] = NULL;
            background = 1;
        }
        if (!failed)
        {
            execute(start, background);
        }

        for (i = 0; i < token_count; i++)
            free(tokens[i]);
        free(tokens);
    }

    return 0;
}

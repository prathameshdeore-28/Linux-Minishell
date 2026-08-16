#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio_ext.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

void N_PIPE(char *argv[], int *cmdPos, int instructions)
{
    int track_cmd = 0;
    int fd[2];
    int ret;

    for (int i = 0; i < instructions; i++)
    {
        if (i != instructions - 1)
            pipe(fd);

        ret = fork();

        if (ret > 0)
        {
            // Parent Execution
            if (i != instructions - 1)
            {
                track_cmd++;
                close(0);
                close(fd[1]);
                dup(fd[0]);
                close(fd[0]);
            }

            wait(NULL);
        }
        else if (ret == 0)
        {
            // child Execution
            if (i != instructions - 1)
            {
                close(fd[0]);
                close(1);
                dup(fd[1]);
                close(fd[1]);
            }

            execvp(argv[cmdPos[track_cmd]], argv + cmdPos[track_cmd]);
        }
    }
}

void Execute_External_cmd(char *User_str)
{

    char *cmds[20];
    char *temp = NULL;
    int index = 0;
    int cmdPos[20];

    int instruction_cnt = 1;

    int i = 0;
    int l = 0;
    int k = 0;

    cmdPos[k++] = 0;

    temp = (char *)malloc(10);

    while (User_str[i] != '\0')
    {
        if (User_str[i] == '|')
        {
            i += 2;
            cmds[index++] = NULL;
            cmdPos[k++] = index;
            instruction_cnt++;
        }
        else if (User_str[i] == ' ')
        {
            temp[l] = '\0';
            cmds[index++] = temp;
            temp = (char *)malloc(10);
            i++;
            l = 0;
        }
        else
        {
            temp[l++] = User_str[i++];
        }
    }

    temp[l] = '\0';
    cmds[index++] = temp;
    cmds[index] = NULL;

    if (instruction_cnt > 1)
    {
        // NPIPE LOGIC
        N_PIPE(cmds, cmdPos, instruction_cnt);
    }
    else if (instruction_cnt == 1)
    {
        execvp(cmds[0], cmds);
    }
}

int main()
{
    int stdin_bk = dup(0);
    int stdout_bk = dup(1);

    while (1)
    {
        char str[50];
        printf("Enter cmd\n");
        scanf("%[^\n]", str);
        getchar();
        // printf("cmd entered is %s\n", str);

        Execute_External_cmd(str);
        close(0);
        close(1);
        dup(stdin_bk);
        dup(stdout_bk);
    }
}
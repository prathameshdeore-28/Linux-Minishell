#include "Minishell.h"

extern char *External_cmds[]; // After extracting external cmd from file will put into this array

extern char *internal_cmd[] ;



// Internal Cmd will be kept into this array

extern char User_Input[100];
extern char prompt[];
extern char *Argv_Userinput[50];

extern struct node* Head;

extern int pid;

void Signal_Handling(int signum)
{
    if(signum == SIGINT)
    {
        if(pid == 0)
        {
           
            printf("\n%s_$", prompt);
            fflush(stdout);
           
        }
       
    }
    else if(signum == SIGTSTP)
    {
        if(pid > 0)
        {
           // printf("cmd :- %s\n", User_Input);
            insert_first(&Head);
        }
        else
        {
            printf("\n%s_$", prompt);
            fflush(stdout);
        }
    }
    else if(signum ==  SIGCHLD)
    {
        waitpid(-1, NULL, WNOHANG);
    }
    
}

void Extract_External_cmd()
{
    int fd = open("External_cmd.txt", O_RDONLY);

    if (fd == -1)
    {
        printf("File Not Found\n");
    }

    char ch;
    int local_array_index = 0;
    int externalcmd_index = 0;
    int string_len = 0;
    char str_temp[50];
    char *temp = NULL;

    while (read(fd, &ch, 1) == 1)
    {
        if (ch != '\n' && ch != '\r')
            str_temp[local_array_index++] = ch;

        else if (ch == '\n')
        {
            str_temp[local_array_index] = '\0';

            string_len = strlen(str_temp);

            temp = (char *)malloc(string_len + 1);

            strcpy(temp, str_temp);

            External_cmds[externalcmd_index] = temp;

            // printf("%s\n", External_cmds[externalcmd_index]);

            externalcmd_index++;

            local_array_index = 0;
        }
    }

    // printf("%d\n", ChkCmdType("zcmp"));
}

char *Get_cmd(char *input_str)
{
    char temp[100];

    int i = 0;

    while (i < 99 && input_str[i] != '\0' && input_str[i] != ' ')
    {
        temp[i] = input_str[i];
        i++;
    }

    temp[i] = '\0';

    char *str = (char *)malloc(i + 1);
    strcpy(str, temp);

    return str;
}

int ChkCmdType(char *cmd)
{

    for (int i = 0; i < 149; i++)
    {
        if (strcmp(cmd, External_cmds[i]) == 0)
        {
            // printf("this is External\n");
            return EXTERNAL_CMD;
        }
    }

    for (int i = 0; i < 7; i++)
    {

        if (strcmp(cmd, internal_cmd[i]) == 0)
        {
            // printf("this is Internal\n");
            return BUILTIN_CMD;
        }
    }

    return NO_CMD;
}

void N_PIPE(char *argv[], int *cmdPos, int instructions)
{
    int track_cmd = 0;
    int fd[2];
    int ret;

    int stdin_bk = dup(0);
    int stdout_bk = dup(1);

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

             //wait(NULL);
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

    for(int i = 0; i < instructions; i++)
    wait(NULL);

    close(0);
    close(1);
    dup(stdin_bk);
    dup(stdout_bk);
}

void Start_shell()
{
    printf("************************************************************************\n");
    printf("\n\n Linux cmd Minishell \n\n");
    printf("************************************************************************\n");

}

void insert_first(struct node** Head)
{
   if( (*Head) == NULL)
   {
       struct node* newNode = (struct node*) malloc (sizeof(struct node));
       newNode ->next = NULL;
       newNode -> pid = pid;
       strcpy(newNode -> cmd, User_Input);

       (*Head) = newNode; 
   }
   else if(*Head != NULL)
   {
       struct node* newNode = (struct node*) malloc (sizeof(struct node));
       newNode ->next = NULL;
       newNode -> pid = pid;
       strcpy(newNode -> cmd, User_Input);

       newNode -> next = *Head;
       *Head = newNode;
   }

   //PrintList(*Head);
}

void PrintList(struct node* Head)
{
    while(Head != NULL)
    {
        printf("%s  => %d\n", Head -> cmd, Head -> pid);
        Head = Head -> next;
    }
}


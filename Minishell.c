#include "Minishell.h"

char *External_cmds[155]; // After extracting external cmd from file will put into this array

char *internal_cmd[] = {"echo", "cd", "pwd", "exit", "jobs", "fg", "bg", NULL};

// Internal Cmd will be kept into this array



extern char User_Input[100];
extern char prompt[];
char *Argv_Userinput[50];

int pid;
int status;

struct node *Head = NULL;

void Scan_Input(char *prompt, char *input_str)
{
    Extract_External_cmd();
    char *temp = NULL;
    int cmd_type;
    signal(SIGINT, Signal_Handling);
    signal(SIGTSTP, Signal_Handling);

    while (1)
    {

        printf(ANSI_COLOR_MAGENTA "%s_$ "ANSI_COLOR_RESET, prompt);
        // fflush(stdout);

        scanf("%[^\n]", User_Input);
        getchar();
        fflush(stdout);
        // fgets(User_Input, 100, stdin);

        User_Input_Refinement_Validations(User_Input);

        if ((temp = chk_Prompt_change_Input(User_Input)) != NULL)
        {
            strcpy(prompt, temp);
            continue;
        }

        temp = Get_cmd(User_Input);

        // printf("%s ", temp);
        cmd_type = ChkCmdType(temp);

        if (cmd_type == BUILTIN_CMD)
        {
            
            Execute_Internal_cmd(User_Input);
            // printf("Bultin\n");
        }
        else if (cmd_type == EXTERNAL_CMD)
        {
            pid = fork();

            if (pid == 0)
            {
                // external cmd execute
                signal(SIGINT, SIG_DFL); // MAKE ALL SIGNAL DEFAULT SO THAT IN CHILD THEY SHOULD EXECUTE AS DEF
                signal(SIGTSTP, SIG_DFL);

                Execute_External_cmd(input_str); // Create a Child Process and execute the cmd there
                // this will not affect the main process execution

                exit(0); 
            }
            else if (pid > 0)
            {
                // Parent Process
                waitpid(pid, &status, WUNTRACED);

                // wait(NULL);
                pid = 0;
            }
        }
        else
        {
            printf(ANSI_COLOR_RED "cmd not found\n" ANSI_COLOR_RESET);
        }

       // printf("Reached Here Testpoint 1\n");

        memset(User_Input, 0, 100);
    }
}

char *chk_Prompt_change_Input(char *user_str)
{
    if (strncmp("PS1=", user_str, 4) == 0)
    {
        if (strlen(user_str) > 4 && user_str[4] != ' ')
        {
            int i = 0;
            while (user_str[i] != '\0' && user_str[i] != ' ')
                i++;

            user_str[i] = '\0';
            return user_str + 4;
        }
    }

    return NULL;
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

void Execute_Internal_cmd(char *user_ip)
{
    // chk for pwd
    if (strncmp(user_ip, "pwd", 3) == 0)
    {
        if (strlen(user_ip) == 3 || (strlen(user_ip) > 3 && user_ip[3] == ' '))
        {
            char *PathName = getcwd(NULL, 0);
            printf(ANSI_COLOR_CYAN"%s\n" ANSI_COLOR_RESET, PathName);
        }
    }
    else if (strlen(user_ip) > 3 && strncmp(user_ip, "cd ", 3) == 0)
    {
        int i = 3;
        while (user_ip[i] != '\0' && user_ip[i] == ' ')
            i++;

        char *Pathname = user_ip + i;
        chdir(Pathname);
    }
    else if (strncmp(user_ip, "exit", 4) == 0 || strncmp(user_ip, "exit ", 5) == 0)
    {
        exit(0);
    }
    else if (strstr(user_ip, "jobs"))
    {
        PrintList(Head);
    }
    else if (strstr(user_ip, "fg"))
    {
        if (Head != NULL)
        {
            int ret; int w;
            
           ret = kill(Head->pid, SIGCONT);

           printf(ANSI_COLOR_YELLOW"Continueing Process PID %d kill returned %d\n" ANSI_COLOR_RESET, Head -> pid, ret);

           w = waitpid(Head ->pid, NULL, WUNTRACED);
           //printf("Wait return %d\n", w);

            struct node *temp = Head;
            Head = Head->next;
            free(temp);
        }

        
    }
    else if(strstr(user_ip, "bg"))
    {
         if (Head != NULL)
        {
            int ret; int w;
            
           ret = kill(Head->pid, SIGCONT);

           printf(ANSI_COLOR_YELLOW "In BackGround Continueing Process PID %d kill returned %d\n" ANSI_COLOR_RESET, Head -> pid, ret);

          

            struct node *temp = Head;
            Head = Head->next;
            free(temp);

             signal(SIGCHLD, Signal_Handling);
        }
    }
    else if(!strcmp(user_ip, "echo $$"))
    printf(ANSI_COLOR_CYAN"Process ID %d\n"ANSI_COLOR_RESET, getpid());

    else if(!strcmp(user_ip, "echo $"))
    printf(ANSI_COLOR_CYAN"Process Status %d\n"ANSI_COLOR_RESET, WEXITSTATUS(status));

    else if(!strcmp(user_ip, "echo $shell"))
    printf(ANSI_COLOR_CYAN"%s\n"ANSI_COLOR_RESET, getenv("SHELL"));
}

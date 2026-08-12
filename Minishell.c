#include "Minishell.h"

char *External_cmds[155]; // After extracting external cmd from file will put into this array

char *internal_cmd[] = {"echo", "cd", "pwd", "exit", NULL}; 

// Internal Cmd will be kept into this array

extern char User_Input[100];
extern char prompt[];

void Scan_Input(char* prompt, char* input_str)
{
    Extract_External_cmd();
    char* temp = NULL;
    int cmd_type;

    while(1)
    {
        printf("%s_$ ",prompt);

         scanf("%[^\n]", User_Input);
         getchar();
        //fgets(User_Input, 100, stdin);
        
        if((temp = chk_Prompt_change_Input(User_Input)) != NULL)
        {
            strcpy(prompt, temp);
            continue;
        }

        temp = Get_cmd(User_Input);

        //printf("%s ", temp);
       cmd_type = ChkCmdType(temp);

        if(cmd_type == BUILTIN_CMD)
        {
            Execute_Internal_cmd(User_Input);
            //printf("Bultin\n");
        }
        else if(cmd_type == EXTERNAL_CMD)
        {
           // printf("External\n");
        }
        else
        {
            printf("cmd not found\n");
        }

        memset(User_Input,0,100);



    }
}

char* chk_Prompt_change_Input(char* user_str)
{
    if(strncmp("PS1=", user_str, 4) == 0)
    {
        if(strlen(user_str) > 4 && user_str[4] != ' ')
        {
            int i = 0;
            while(user_str[i] != '\0' && user_str[i] != ' ')
            i++;

            user_str[i] = '\0';
            return user_str + 4;


        }
        
    }

    return NULL;
}

void Extract_External_cmd()
{
    int fd = open("External_cmd.txt",  O_RDONLY);

    if (fd == -1)
    {
        printf("File Not Found\n");
    }

    char ch;
    int local_array_index = 0;
    int externalcmd_index = 0;
    int string_len = 0;
    char str_temp[50];
    char* temp = NULL;

    while(read(fd, &ch, 1) == 1)
    {
        if(ch != '\n' && ch != '\r')
        str_temp[local_array_index++] = ch;

        else if(ch == '\n')
        {
            str_temp[local_array_index] = '\0';

            string_len = strlen(str_temp);

            temp = (char*) malloc (string_len + 1);

            strcpy(temp, str_temp);

            External_cmds[externalcmd_index] = temp;

           // printf("%s\n", External_cmds[externalcmd_index]);

            externalcmd_index++;

            local_array_index = 0;

        }

    }

   // printf("%d\n", ChkCmdType("zcmp"));
    


}

void Execute_External_cmd()
{

}

void Execute_Internal_cmd(char* user_ip)
{
    //chk for pwd
    if(strncmp(user_ip, "pwd", 3) == 0)
    {
        if(strlen(user_ip) == 3 ||(strlen(user_ip) > 3 && user_ip[3] == ' '))
        {
            char* PathName = getcwd(NULL, 0);
            printf("%s\n", PathName);
        }
    }
    else if(strlen(user_ip) > 3 && strncmp(user_ip, "cd ", 3) == 0)
    {
        int i = 3;
        while(user_ip[i] != '\0' && user_ip[i] == ' ')
        i++;

        char* Pathname = user_ip + i;
        chdir(Pathname);

    }
    else if(strncmp(user_ip, "exit", 4) == 0 || strncmp(user_ip, "exit ", 5) == 0)
    {
        exit(0);
    }

}

char* Get_cmd(char* input_str)
{
    char temp[100];

    int i = 0;

    while(i < 99 && input_str[i] != '\0' && input_str[i] != ' ')
    {
        temp[i] = input_str[i];
        i++;
    }

    temp[i] = '\0';

    char* str = (char*) malloc (i + 1);
    strcpy(str, temp);

    return str;
     
}

int ChkCmdType(char* cmd)
{
    
    for(int i = 0; i < 149; i++)
    {
       if(strcmp(cmd, External_cmds[i]) == 0)
       {
        //printf("this is External\n");
        return EXTERNAL_CMD;
       }
        
    }

    for(int i = 0; i < 4; i++)
    {
       
        if(strcmp(cmd, internal_cmd[i]) == 0)
        {
           // printf("this is Internal\n");
            return BUILTIN_CMD;
        }
       
    }

    return NO_CMD;
}
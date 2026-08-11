#include "Minishell.h"

char *External_cmds[155]; // After extracting external cmd from file will put into this array

char *internal_cmd[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL}; 

// Internal Cmd will be kept into this array

void Scan_Input(char* prompt, char* input_str)
{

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

    printf("%d\n", ChkCmdType("zcmp"));
    


}

void Execute_External_cmd()
{

}

void Execute_Internal_cmd()
{

}

void copy_change(char* prompt, char* input_str)
{

}

char* Get_cmd(char* input_str)
{
    char temp[50];

    int i = 0;

    while(input_str[i] != ' ')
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
    
    for(int i = 0; i < 151; i++)
    {
       if(strcmp(cmd, External_cmds[i]) == 0)
        return EXTERNAL_CMD;
    }

    for(int i = 0; i < 10; i++)
    {
        if(strcmp(cmd, internal_cmd[i]) == 0)
        return BUILTIN_CMD;
    }

    return NO_CMD;
}
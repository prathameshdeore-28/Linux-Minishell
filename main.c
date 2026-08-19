#include <stdio.h>
#include "Minishell.h"

char User_Input[100];
char prompt[30] = "PRATHAMESH";

int main()
{
    int ret = fork();

    if(ret == 0)
    {
        
        execl("/usr/bin/clear", "clear", NULL);
        
    }
    else if(ret > 0)
    {
        wait(NULL);
        Start_shell();

    }

    Scan_Input(prompt, User_Input);

    return 0;
}
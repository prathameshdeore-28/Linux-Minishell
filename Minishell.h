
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


#define ANSI_COLOR_RED "\x1b[31m"
#define ANSI_COLOR_GREEN "\x1b[32m"
#define ANSI_COLOR_YELLOW "\x1b[33m"
#define ANSI_COLOR_BLUE "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN "\x1b[36m"
#define ANSI_COLOR_RESET "\x1b[0m"

#define BUILTIN_CMD 1
#define EXTERNAL_CMD 2
#define NO_CMD 3

struct node
{
    int pid;
    char cmd[100];
    struct node* next;

};


void Scan_Input(char *prompt, char *input_str); // All Calls will be invoked from this Function

void Extract_External_cmd(); // External cmds will be read and stored into array by this fun

void Execute_External_cmd(char* User_input); // external cmd execution

void Execute_Internal_cmd(char* user_ip); // Internal cmd execution fun

void copy_change(char *prompt, char *input_str);

char* Get_cmd(char *input_str); // main cmd will be extracted by this fun

int ChkCmdType(char *cmd); // classify wether external or internal cmd

char* chk_Prompt_change_Input(char* user_ip);

void N_PIPE(char* argv[], int* cmdPos, int instructions);

void Start_shell();

void Signal_Handling(int signum);

void insert_first(struct node**);

void PrintList(struct node*);

void User_Input_Refinement_Validations(char* User_Input);
#include <stdio.h>
#include "Minishell.h"

char *External_cmds[155]; // After extracting external cmd from file will put into this array

char *internal_cmd[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL}; 

// Internal Cmd will be kept into this array

int main()
{
    return 0;
}
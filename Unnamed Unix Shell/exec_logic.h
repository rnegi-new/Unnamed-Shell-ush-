#ifndef EXECUTION_SHELL
#define EXECUTION_SHELL

#include "exec_logic.c"

int command_runner(char** argv);
void change_directory(char** argv, int argc);

#endif

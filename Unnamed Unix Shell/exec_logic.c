#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

#include "parser.h"

#define MAX_PATH_LENGHT 500

enum Command_type {
NOT_DECIDED,                /* Command's type is not yet been identified */
NORMAL_COMMAND,             /* Command that are just straight forward, like : echo "Hello World" and "Hello" */
PIPED_COMMAND,              /* Commands that have pipes, like : echo "Hello World" | grep "Hello" */
REDIRECTED_COMMAND,         /* Commands that have redirection of output to a file, like : echo "Hello" >> abc.txt */
CHAINED_COMMAND             /* Commands that do chaining of multiple command, like : echo "Hello" && echo "Hi" */
};

char current_directory[MAX_PATH_LENGHT];

void change_directory(char** argv, int argc){
    if(argc > 2) {
        perror("Too Many Arguments, cd failure");
        return;
    }

    if(strcmp(argv[1], "..") == 0){
        command_remove_culprit(argv[1], "/");
    }

    if(chdir(argv[1]) != 0){
        perror("Directory not found");
        return;
    }

    getcwd(current_directory, MAX_PATH_LENGHT);
}

int command_runner(char** argv){
    /* fork() give us the child process ID */
    pid_t process_id = fork();

    if(process_id == -1){
        perror("fork error\t");
        return -1;
    }

    /* fork() give 0 == success andnow you can do anything with the child process. */
    if (process_id == 0){
        execvp(argv[0], argv);

        /* It will not reach here, if it does, then there is something wrong */
        perror("Execution error");
        _exit(127);
    }

    int status;
    pid_t result_process_id;

    do {
        result_process_id = waitpid(process_id, &status, 0);
    } while(result_process_id == -1 && errno == EINTR);

    if(result_process_id == -1){
        perror("Waitpid error");
        return -1;
    }

    if(WIFEXITED(status)) return WEXITSTATUS(status);
    if(WIFSIGNALED(status)) return 128 + WTERMSIG(status);
    /* 128 is added to seperate SIGNAL termination of programs with normal termination (like error code -1 and all) */

    return -1;
}

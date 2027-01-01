#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

#include "parser.h"
#include "exec_logic.h"

#define COMMAND_SIZE 1024
#define ARGV_SIZE 4096

int command_get(char* get_command){
  printf("%s> ", current_directory);

  // fgets in an if condition is for the tackling of Ctrl+D crime .
  // Ctrl+D shuts down any input given to the terminal and returns the older text till pressed again.
  // It is kinda hard to notice but it has just a simple fix.

  if(!fgets(get_command, (COMMAND_SIZE * sizeof(char*)), stdin)) return 0;

  //Newline is a double agent apparently, it was great but was secretly causing
  //discrimination between "exit" from user and "exit" from programmer.
  //So, I am using an strcspn() for my disposal and time for a new function.
  command_remove_culprit(get_command, "\n");

  return 1;
}

int main(void){

  getcwd(current_directory, MAX_PATH_LENGHT);

  do{
    char command[COMMAND_SIZE];
    char* argv[ARGV_SIZE] = {NULL};
    size_t argc = 0;

    if(!command_get(command)) break;

    if(isspace((unsigned char)command[0])) break;

    if (strcmp(command, "exit") == 0) break;
    argc = command_parser(command, argv);



    if(argv[argc] != NULL){
      if(strcmp(argv[0], "cd") == 0) change_directory(argv, argc);
      else if(strcmp(argv[0], "pwd") == 0) fprintf(stdout, "\nCurrent working directory: %s\n\n", current_directory);
      else command_runner(argv);
    }


    /* This way the argv is resetted to 0 without doing anything insane.
     * This is not a great way, and I know that I will be roasted for this.
     * I have idea if it will work at all.
     *
     * Good news: It worked somehow, I have no idea how.
     */

    argc = 0;
  }while(TRUE);

  return 0;
}

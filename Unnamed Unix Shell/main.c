#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "exec_logic.h"

#define TRUE 1
#define FALSE 0

#define COMMAND_SIZE 32
#define ARGV_SIZE 128

void command_remove_culprit(char* get_command, char* remove_part){
  //Probably a bad choice but gotta do it.
  //Warning: This removes a whole segment than just a single character.

  int part_position = strcspn(get_command, remove_part);
  get_command[part_position] = '\0';
  //Direct removal of anything after and including the part needed to be removed.
}

int command_get(char* get_command){
  printf("%s >", current_directory);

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
  char* command = malloc(COMMAND_SIZE * sizeof(char*));
  char** argv = malloc(ARGV_SIZE * sizeof(char*) * COMMAND_SIZE);
  int argc = 0;

  getcwd(current_directory, MAX_PATH_LENGHT);

  do{
    if(!command_get(command)) break;
    if (strcmp(command, "exit") == 0) break;
    argc = command_parser(command, argv);

    if(argc >= 0){
      if(strcmp(argv[0], "cd") == 0) change_directory(argv, argc);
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

  free(command);
  free(argv);
  return 0;
}

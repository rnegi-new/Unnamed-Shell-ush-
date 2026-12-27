#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "exec_logic.h"

#define TRUE 1
#define FALSE 0

#define COMMAND_SIZE 32
#define ARGV_SIZE 128

void command_remove_culprit(char* get_command, char* culprit_part){
  //Bug so insane that I had to make a new function just to handle it.
  //Probably a bad choice but gotta do it.
  //Warning: This removes a whole segment than just a single character.

  int culprit_position = strcspn(get_command, culprit_part);
  get_command[culprit_position] = '\0';
  //Direct termination
}

int command_get(char* get_command){
  printf("%s >", current_directory);

  //Mr. Indie from future, if you are seeing please know that fgets() size was the problem
  //S, rather than getting creative and funky with fgets, I used getline.
  //Please fuck the idea than I can rebuilt it with fgets because it is too fucking hard than I thought.

  //Fuck, getline didn't work. I thought I was right but I guess I have to scanf this shit.

  //Fuck, even the scanf doesn't work.
  //Let's try the good ol' fgets.
  //Also, fgets in an if condition is for the tackling of Ctrl+D crime.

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

    /* TIME TO RUN THE COMMAND AND WISH BAD DOESN'T HAPPEN */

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

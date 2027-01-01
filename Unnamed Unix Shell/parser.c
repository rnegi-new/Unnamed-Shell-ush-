#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

#define SINGLE_QUOTES '\''
#define DOUBLE_QOUTES '\"'


//TODO: when I entered : git commit -a -m "Message"
// Parser removed the last letter for no reason
// It make the last letter a Null terminator for no reason.
// Find thereason and fix it
// Fix it

inline int isspace(unsigned char character){
    return (character == ' ');
}

inline void command_remove_culprit(char* get_command, char* remove_part){
  //Probably a bad choice but gotta do it.
  //Warning: This removes a whole segment than just a single character.

  int part_position = strcspn(get_command, remove_part);
  get_command[part_position] = '\0';
  //Direct removal of anything after and including the part needed to be removed.
}

size_t command_parser(char command[], char* argv[]){
    //Gotta put const to make the pointer constant to change the command buffer with read.

    const char* read_from = command;
    char* write_from = command;
    size_t arg_index = 0;
    char quote_encountered = '\0';
    char last_element = '\0';
    int is_string = FALSE;

    for(; *read_from != '\0'; ){
        arg_index++;

        if( (*read_from == SINGLE_QUOTES || *read_from == DOUBLE_QOUTES) && last_element != *read_from){

            if(is_string && quote_encountered == *read_from){
                last_element = *read_from;
                write_from++;
                read_from++;

                continue;
            }

            is_string = !is_string; //Cheap loop between true and false

            if(quote_encountered != '\0') quote_encountered = *read_from;
            else quote_encountered = '\0';

            *write_from = '\0';
            write_from++;
            read_from++;
            continue;

        }

        if(isspace((unsigned char) *read_from) && !is_string){
            if(last_element != *read_from) *write_from = '\0';

            last_element = *read_from;
            write_from++;
            read_from++;

            continue;
        }

        last_element = *read_from;
        *write_from++ = *read_from++;
    }
    *write_from = '\0';

    size_t argc = 0;

    argv[argc] = &command[argc];

    //This part is done
    //This loop assigns the memory address of each element to argv element
    for(size_t i = 0; i < arg_index; i++){
        if( command[i] == '\0' && command[(i + 1)] != '\0'){
            argv[++argc] = &(command[ (i + 1) ]);
            continue;
        }
    }

    return argc;
}

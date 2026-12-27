#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/*
 * NORMAL : it defines the text that are outside double or single quotes
 *          This way we can ensure the string are provided without breaking them into multiple arguments.
 *
 * STRINGS : Strings are values that are inside single or double quotes.
 *           The value is not seperated and must go at once as intended.
 */

enum Data_type {NORMAL, STRING};

/* TODO: Make the command parsed on the basis of the spaces and add them to a list.
 *       See test_py/parser.py for further knowledge
*/

int command_parser(char* command, char** argv){
    int argc = 0;
    char* temp = malloc(strlen(command) + 1);
    int temp_index = 0;

    enum Data_type type = NORMAL;

    if(!temp){
        free(temp);
        temp = NULL;
        return argc;
    }

    for(uint16_t i = 0; i < strlen(command) + 1; i++){
        if(command [i] == '\'' || command[i] == '\"') {
            /*
             * Note:
             * Please do not try this as it is not gurantee if it will work and it will break as soon as another data type is introduced.
             * I am trying to find a better soultion to this and will be available in near future.
             */

            type = (!type);
            continue;
        }

        if(command[i] == ' ' && type != STRING){
            temp[temp_index] = '\0';
            argv[argc] = malloc(strlen(temp) * sizeof(char *));
            strcpy(argv[argc++], temp);

            temp[0] = '\0';
            temp_index = 0;
            continue;
        }

        temp[temp_index++] = command[i];
    }

    if(command [-1] != '\'' || command[-1] != '\'') {
        temp[temp_index] = '\0';
        argv[argc] = malloc(strlen(temp) * sizeof(char *));
        strcpy(argv[argc++], temp);

        temp[0] = '\0';
        temp_index = 0;
    }

    free(temp);

    return argc;
}

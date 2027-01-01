
#ifndef PARSER_H
#define PARSER_H
#include "parser.c"

void command_remove_culprit(char* get_command, char* remove_part);
size_t command_parser(char* command, char** argv);

#endif

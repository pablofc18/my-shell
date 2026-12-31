#ifndef PARSER_H
#define PARSER_H

#define MAX_ARGS 64

// separates line in words and saves it in args, ending in NULL
// returns num of words
int parse_line(char *line, char *args[MAX_ARGS]);

#endif

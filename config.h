#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include <stdio.h>

bool attempt_file_open(char *filename, FILE **f);

//void create_morse_txt();

char *guess_direction(char *input);

//bool morse_txt_check(FILE *f);

bool check(int linec, char *character, char *combination);

bool argcheck(int argc, char **argv);

void dirhandle(char **dir, char *input);

void remove_redundant_whitespaces(char *input);

#endif
#ifndef TRANSLATE_H
#define TRANSLATE_H

#include <stdbool.h>
#include "binarytree.h"

typedef struct Morse {
    char *morse;
    struct Morse *next;
} Morse;

bool morse_to_ascii(char *input, Tree *root);
bool ascii_to_morse(char *input, Tree *root);

bool translate(char *input, char *dir, Tree *root);

#endif
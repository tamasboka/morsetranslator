#ifndef SETUP_H
#define SETUP_H

#include <stdio.h>

typedef struct Tree {
    char character;
    struct Tree *left;
    struct Tree *right;
} Tree;

Tree *create_morse_tree(FILE *f);

void free_tree(Tree *branch);

#endif
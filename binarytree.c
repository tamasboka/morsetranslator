#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "debugmalloc.h"
#include "config.h"
#include "binarytree.h"

void free_tree(Tree *branch) {
    if (branch == NULL)
        return;
    
    free_tree(branch->left);
    free_tree(branch->right);
    free(branch);
}

/**
 * A dekódoló fa egy pontját elkészíti.
 * @param character A pont karaktere.
 * @return A pont dinamikusan foglalt memóriacíme.
 */
static Tree *create_node(char character) {
    Tree *n = (Tree*) malloc(sizeof(Tree));
    if (n == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return NULL;
    }
    n->character = character;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/**
 * Megvizsgálja, hogy egy adott pont adott irányán létezik-e már pont.
 * @param *from A vizsgálandó pontra mutató pointer
 * @param dir Az irány pont vagy kotőjel karakterrel megadva. 
 */
static bool node_exists(Tree *from, char dir) {
    if (dir == '.') {
        return from->left != NULL;
    } else {
        return from->right != NULL;
    }
}

/**
 * Egy pont után adott irányba beszúr egy újat.
 * @param previous Annak a pontnak a címe, ami után legyen az új beszúrva.
 * @param next AZ új pont címe.
 * @param sign Az irány, ez vagy pont vagy kötőjel karakter. Pont, ha leftra, kötőjel, ha rightra történjen a beszúrás.
 */
static void add_node(Tree *previous, Tree *next, char dir) {
    if (dir == '.') {
        previous->left = next;
    } else {
        previous->right = next;
    }
}

/**
 * A teljes morze dekódoló fa előállítása.
 * @param *f FILE típusú pointer, ami a megvalósítandó morze dekódoló fa fájljára mutat.
 * @return A dekódoló fa kezdőpontja
 */
Tree *create_morse_tree(FILE *f) {
    char combination[50]; // lehet kéne javítani
    char character[50];

    char line[100];
    Tree *root = create_node(' ');
    if (root == NULL) {
        return NULL;
    }

    int linec = 0;
    while (fgets(line, 100, f)) {

        combination[0] = '\0';
        character[0] = '\0';

        sscanf(line, "%[^:]:%s", character, combination);
        linec++;
        if (!check(linec, character, combination)) {
            free_tree(root);
            return NULL;
        }
        Tree *current = root;
        for (int i = 0; combination[i] != '\0'; i++) {
            char sign = combination[i];
            // ilyenkor kerüljön erre a helyre egy üres node, ez ahhoz kell, hogy az út bejárható lehessen.
            if (!node_exists(current, sign)) {
                Tree *empty = create_node('\n');
                add_node(current, empty, sign);
            }
            if (sign == '.') {
                current = current->left;
            } else {
                current = current->right;
            }
            
        }
        if (current->character != '\n') {
            printf("A %s több helyen is szerepel! %c:%s és %s:%s\n", combination, current->character, combination, character, combination);
            free_tree(root);
            return NULL;
        }
        current->character = character[0];
    }
    return root;
}
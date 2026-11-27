#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "translate.h"
#include "debugmalloc.h"

/**
 * Kiveszi a felesleges spaceket a string elejéről és végéről.
 */
/*char *trim(char *input) {

}*/

static void free_format(Morse *morse) {
    Morse *i = morse;
    while (i != NULL) {
        Morse *next = i->next;
        free(i->morse);
        free(i);
        i = next;
    }
}

/**
 * Feldarabolja a stringet egy szeparáló karakter szerint és alkot belőle egy Morse típusú láncolt listát.
 * @param *input Beviteli string
 * @param split Szeparáló karakter
 * @return Láncolt lista, amiben elválasztó karakter szerint vannak elválasztva a dinamikusan foglalt karakterláncok.
 */
static Morse *format(char *input, char split) {

    Morse *tail = NULL;
    Morse *start = NULL;

    int len = 0;
    char *morse = NULL;
    char *new = NULL;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != split) {
            new = malloc((++len+1) * sizeof(char));
            if (new == NULL) {
                printf("Nem sikerült memóriát foglalni!\n");
                return NULL;
            }
            if (morse != NULL) {
                strcpy(new, morse);
                free(morse);
            }
            new[len-1] = input[i];
            new[len] = '\0';
            morse = new;
        } else {
            //printf("(%s)\n", morse);
            Morse *newmorse = malloc(sizeof(Morse));
            if (newmorse == NULL) {
                printf("Nem sikerült memóriát foglalni!\n");
                return NULL;
            }
            newmorse->morse = new;
            newmorse->next = NULL;
            if (tail != NULL) {
                tail->next = newmorse;
                tail = tail->next;
            } else {
                start = newmorse;
                tail = newmorse;
            }
            len = 0;
            morse = NULL;
            new = NULL;
        }
    }
    Morse *newmorse = malloc(sizeof(Morse));
    if (newmorse == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return NULL;
    }
    newmorse->morse = new;
    newmorse->next = NULL;
    if (tail != NULL) {
        //tail = newmorse;
        tail->next = newmorse;
        tail = tail->next;
    } else {
        start = newmorse;
        tail = start;
    }
    //free(new);
    //printf("%d", start->next == NULL);

    return start;
}

/**
 * Morze dekódoló fa és morze bevitel szerint kikeresi a megfelelő ASCII karaktert.
 * @param *input A bevitel morze kódban megadva.
 * @param *root A Tree típusú dekódoló fa gyökér eleme.
 */
bool morse_to_ascii(char *input, Tree *root) {
    Morse *morse = format(input, ' ');
    
    char *output = malloc(sizeof(char));
    if (output == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return false;
    }
    output[0] = '\0';
    int output_len = 0;
    for (Morse *i = morse; i != NULL; i = i->next) {
        Tree *current = root;
        for (int idx = 0; i->morse[idx] != '\0'; idx++) {
            if (i->morse[idx] == '.') {
                if (current->left == NULL) {
                    printf("A %s kombinációt nem tartalmazza a morse.txt!\n", i->morse);
                    free_format(morse);
                    free(output);
                    return false;
                }
                current = current->left;
            } else if (i->morse[idx] == '-') {
                if (current->right == NULL) {
                    printf("A %s kombinációt nem tartalmazza a morse.txt!\n", i->morse);
                    free(output);
                    free_format(morse);
                    return false;
                }
                current = current->right;
            }
            if (current->character == '\n') {
                printf("A %s kombinációt nem tartalmazza a morse.txt!\n", i->morse);
                free(output);
                free_format(morse);
                return false;
            }
        }
        char *temp = malloc((++output_len + 1) * sizeof(char));
        if (temp == NULL) {
            printf("Nem sikerült memóriát foglalni!\n");
            return false;
        }
        strcpy(temp, output);
        free(output);
        output = temp;
        output[output_len-1] = current->character;
        output[output_len] = '\0';
        //current = root;
        //free(temp);
    }

    printf("%s\n", output);
    free_format(morse);
    free(output);
    return true;
}

/**
 * Egy karakter morze megfelelőjét kikereső rekurzív függvény.
 * @param character A keresendő ascii karakter.
 * @param *current A jelenlegi utat bejárt morze kombináció.
 * @param len A morze kombináció eddigi hossza.
 * @param *branch Tree típusú bináris dekódoló fa jelenleg vizsgálni kívánt ága.
 * @return NULL, ha még fut a keresés, vagy nincs talált kombináció. Dinamikusan foglalt string a morze kombinációval, ha meg lett találva a helyes ág.
 */
static char *find_morse(char character, char *current, int len, Tree *branch) {
    if (branch == NULL) {
        free(current);
        return NULL;
    }
    current = realloc(current, (len + 1) * sizeof(char));
    current[len - 1] = '\0';
    if (branch->character == character) {
        return current;
    }

    char *left_comb = malloc((len + 1) * sizeof(char));
    if (left_comb == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return NULL;
    }
    strcpy(left_comb, current);
    left_comb[len - 1] = '.';
    left_comb[len] = '\0';

    char *left = find_morse(character, left_comb, len + 1, branch->left);
    if (left != NULL) {
        free(current);
        return left;
    }
    
    char *right_comb = malloc((len + 1) * sizeof(char));
    if (right_comb == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return NULL;
    }
    strcpy(right_comb, current);
    right_comb[len - 1] = '-';
    right_comb[len] = '\0';
    
    char *right = find_morse(character, right_comb, len + 1, branch->right);
    if (right != NULL) {
        free(current);
        return right;
    }
    
    //free(left_comb);
    //free(right_comb);
    free(current);
    return NULL;
}

/**
 * Egy ASCII szöveg átfordítása morze kód megfelelőjére.
 * @param *input A bemeneti ascii szöveg.
 * @param *root Egy Tree típusú változó, ami a morze kódoló fa gyökér eleme. 
 */
bool ascii_to_morse(char *input, Tree *root) {
    char *combination = malloc(1 * sizeof(char));
    if (combination == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return false;
    }
    combination[0] = '\0';

    char *out = malloc(1 * sizeof(char));
    if (out == NULL) {
        printf("Nem sikerült memóriát foglalni!\n");
        return false;
    }
    out[0] = '\0';
    int outlen = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != ' ') {
            char *found = find_morse(input[i], combination, 1, root);
    
            if (found != NULL) {
                combination = found;
                int comblen = strlen(combination);
    
                out = realloc(out, (outlen + comblen + 1) * sizeof(char));
                strcpy(out + outlen, combination);
                outlen += comblen;
                out[outlen] = '\0';
    
                if (input[i + 1] != '\0' && strcmp(combination, "") != 0) {
                    out = realloc(out, (outlen + 2) * sizeof(char));
                    out[outlen] = ' ';
                    outlen++;
                    out[outlen] = '\0';
                }
            } else {
                printf("Hiba a morse.txt-ben! A fájl nem tartalmazza a %c karaktert!\n", input[i]);
                free(out);
                return false;
            }
        } else {
            out = realloc(out, (outlen + 3) * sizeof(char));
            out[outlen] = '/';
            out[outlen+1] = ' ';
            outlen += 2;
            out[outlen+2] = '\0';
        }
    }
    printf("%s\n", out);
    free(combination);
    free(out);
    return true;
}
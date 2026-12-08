#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "translate.h"
#include "debugmalloc.h"
#include "config.h"

// Ez a ascii_to_morse fuggvenyhez kell hogy, kicsit atlathatobb es konyebben kezelheto lehessen a fuggveny, mellesleg joval rovidebb is
// Lenyegeben ez a morze kimenet felepiteseert felelos struktura
typedef struct MorseOut {
    char *current_combination;
    char *out;
    int outlen;
} MorseOut;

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
 * Beszúr címszerinti paraméterátadással egy új elemet a morze kód láncolt lista végére
 * @param **start A láncolt lista legelső eleme
 * @param **tail A láncolt lista utolsó eleme
 * @param **new Az új elem amit hozzá kell szúrni
 * @return true, ha sikerült és false, ha sikertelen
 */
static bool insert_morse(Morse **start, Morse **tail, char **new) {
    Morse *newmorse = malloc(sizeof(Morse));
    if (!newmorse) {
        free(*new);
        free_format(*start);
        printf("Nem sikerult memoriat foglalni!\n");
        return false;
    }
    newmorse->morse = *new;
    newmorse->next = NULL;
    if (*tail != NULL) {
        (*tail)->next = newmorse;
        *tail = (*tail)->next;
    }    
    else {
        *start = newmorse;
        *tail = newmorse;
    }
    *new = NULL;
    return true;
}

/**
 * Feldarabolja a stringet egy szeparáló karakter szerint és alkot belőle egy Morse típusú láncolt listát.
 * @param *input Beviteli string
 * @param split Szeparáló karakter
 * @return Láncolt lista, amiben elválasztó karakter szerint vannak elválasztva a dinamikusan foglalt karakterláncok.
 */
static Morse *format(char *input, char split) {

    Morse *tail = NULL, *start = NULL;

    int len = 0;
    char *morse = NULL, *new = NULL;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != split) {
            new = malloc((++len+1) * sizeof(char));
            if (new == NULL) {
                free_format(start);
                printf("Nem sikerult memoriat foglalni!\n");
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
            if (!insert_morse(&start, &tail, &new)) {
                return NULL;
            }
            morse = NULL;
        }
    }
    Morse *newmorse = malloc(sizeof(Morse));
    if (newmorse == NULL) {
        free(new);
        printf("Nem sikerult memoriat foglalni!\n");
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
 * Kezel egy olyan esetet, amiben egy adott morse nem létezik
 * @param *morse A morze kódos láncolt lista
 * @param *output Az eddig felépített szöveges kimenet
 * @param *i A morze listának annak a része, ami hibás
 */
static void handle_failed_find(Morse *morse, char *output, Morse *i) {
    printf("A %s kombinaciot nem tartalmazza a morse.txt!\n", i->morse);
    free_format(morse);
    free(output);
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
        free_format(morse);
        printf("Nem sikerult memoriat foglalni!\n");
        return false;
    }
    output[0] = '\0';
    int output_len = 0;
    for (Morse *i = morse; i != NULL; i = i->next) {
        Tree *current = root;
        for (int idx = 0; i->morse[idx] != '\0'; idx++) {
            if (i->morse[idx] == '.') {
                if (current->left == NULL) {
                    handle_failed_find(morse, output, i);
                    return false;
                }
                current = current->left;
            } else if (i->morse[idx] == '-') {
                if (current->right == NULL) {
                    handle_failed_find(morse, output, i);
                    return false;
                }
                current = current->right;
            }
            if (current->character == '\n') {
                handle_failed_find(morse, output, i);
                return false;
            }
        }
        char *temp = malloc((++output_len + 1) * sizeof(char));
        if (temp == NULL) {
            free(output);
            free_format(morse);
            printf("Nem sikerult memoriat foglalni!\n");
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
        free(current);
        printf("Nem sikerult memoriat foglalni!\n");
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
        free(current);
        printf("Nem sikerult memoriat foglalni!\n");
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
 * Kezeli a sikertelen realloc hívást
 * @param *combination A dinamikusan foglalt string, aminek nem lehetett új memóriát foglalni.
 */
static void handle_fail_realloc(char *combination) {
    free(combination);
    printf("Nem sikerult memoriat foglalni!\n");
}

/**
 * Realloc-kolja a címszerint átadott stringet új méret alapján és kezel sikertelen memóriafoglalás hibát
 * @param **out Az realloc-kolni kívánt string
 * @param new_size Új méret
 * @param *combination Sikertelen memóriafoglaláshoz szükséges. Az ascii eddigi morze kombinációja
 * @return Bool érték az alapján, hogy sikeres-e volt az új memóriafoglalás
 */
static bool realloc_out(char **out, int new_size, char *combination) {
    *out = realloc(*out, new_size * sizeof(char));
    if (*out == NULL) {
        handle_fail_realloc(combination);
        return false;
    }
    return true;
}

static char *alloc_empty_str(int n) {
    char *str = malloc(n * sizeof(char));
    if (str == NULL) {
        printf("Nem sikerult memoriat foglalni!\n");
        return NULL;
    }
    str[0] = '\0';
    return str;
}

static bool handle_found_morse(MorseOut *builtmorse, char *found, int i, char *input) {
    if (found != NULL) {
        builtmorse->current_combination = found;
        int comblen = strlen(builtmorse->current_combination);
    
        if (!realloc_out(&(builtmorse->out), builtmorse->outlen + comblen + 1, builtmorse->current_combination)) {
            return false;
        }
        strcpy(builtmorse->out + builtmorse->outlen, builtmorse->current_combination);
        builtmorse->outlen += comblen;
    
        if (input[i + 1] != '\0' && strcmp(builtmorse->current_combination, "") != 0) {
            if (!realloc_out(&(builtmorse->out), builtmorse->outlen + 2, builtmorse->current_combination)) {
                return false;
            }
            builtmorse->out[builtmorse->outlen++] = ' ';
            builtmorse->out[builtmorse->outlen] = '\0';
        }
    } else {
        //printf("\n\n%s\n\n", out);
        if (!realloc_out(&(builtmorse->out), 1, builtmorse->current_combination)) {
            return false;
        }
        printf("Hiba a morse.txt-ben! A fajl nem tartalmazza a %c karaktert!\n", input[i]);
        return false;
    }
    return true;
}

/**
 * Egy ASCII szöveg átfordítása morze kód megfelelőjére.
 * @param *input A bemeneti ascii szöveg.
 * @param *root Egy Tree típusú változó, ami a morze kódoló fa gyökér eleme. 
 */
bool ascii_to_morse(char *input, Tree *root) {

    MorseOut *foundm = (MorseOut*) malloc(sizeof(MorseOut));
    if (foundm == NULL) {
        printf("Nem sikerult memoriat foglalni!\n");
        return false;
    }

    foundm->current_combination = alloc_empty_str(1);
    if (foundm->current_combination == NULL) return false;

    foundm->out = alloc_empty_str(1);
    if (foundm->out == NULL) {
        free(foundm->current_combination);
        return false;
    }

    foundm->outlen = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != ' ') {
            char *found = find_morse(input[i], foundm->current_combination, 1, root);

            if (!handle_found_morse(foundm, found, i, input)) {
                free(foundm->out);
                free(foundm);
                return false;
            }
        } else {
            if (!realloc_out(&(foundm->out), foundm->outlen + 3, foundm->current_combination)) return false;
            foundm->out[foundm->outlen++] = '/';
            foundm->out[foundm->outlen++] = ' ';
            foundm->out[foundm->outlen] = '\0';
        }
    }
    printf("%s\n", foundm->out);
    free(foundm->current_combination);
    free(foundm->out);
    free(foundm);
    return true;
}

/**
 * Elvégzi a teljes fordítást és sikeres fordítás alapján ad vissza bool értéket
 * @param *input A fordítani kívánt string
 * @param *dir A fordítási irány
 * @param *root Morze dekódoló bináris fa, ami alapján fog történni a fordítás
 * @return true, ha sikeresen fordított és false, ha sikertelen
 */
bool translate(char *input, char *dir, Tree *root) {
	char *guessed_dir = guess_direction(input);
	if (strcmp(dir, "-d") == 0 && strcmp(guessed_dir, "-d") == 0) {
		bool success = morse_to_ascii(input, root);
		if (!success) {
			return false;
		}
	} else if (strcmp(dir, "-d") == 0 && strcmp(guessed_dir, "-d") != 0) {
		printf("ASCII szoveget nem lehet dekodolni!\n");
		return false;
	} else {
		bool success = ascii_to_morse(input, root);
		if (!success) {
			return false;
		}
	}
	return true;
}
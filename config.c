#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "config.h"

/**
 * Megpróbál egy megadott nevű fájlt megnyitni egy FILE pointerbe. A sikeres megnyitástől függően ad vissza bool értéket.
 * @param *filename A megnyitandó file neve.
 * @param **f A FILE pointer címe, amibe kerüljön a megnyitott file.
 * @return true, ha sikerült megnyitni. false, ha nem sikerült.
 */
bool attempt_file_open(char *filename, FILE **f) {
    *f = fopen(filename, "r");
    if (*f == NULL) {
        return false;
    }
    return true;
}

/**
 * A függvény a megadott string alapján kitalálja, hogy melyik a helyes fordítási irány.
 * @param *input A vizsgálandó string.
 * @return "-e", ha az irány enkódoló (bevitel ascii -> kimenet morze) vagy "-d", ha az irány dekódoló (bevitel morze -> kimenet ascii).
 */
char *guess_direction(char *input) {
    //printf("%s", input);
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] != '.' && input[i] != '-' && input[i] != ' ' && input[i] != '/') {
            return "-e";
        }
    }
    return "-d";
}

/**
 * Ellenőrzi a helyes bemenetet a bemenetek darabszámával és argumentumaival
 * @param argc Bemenetek darabszáma
 * @param argv Argumentumok
 */
bool argcheck(int argc, char **argv) {
	if (argc < 2 || argv[1] == NULL) {
		printf("Nincs megadva input!\n");
		return false;
	}
	return true;
}

/**
 * Címszerinti paraméterátadással kezeli az irányt
 * @param **dir Az irány string típusú változó címe
 * @param *input A bemeneti szöveg
 */
void dirhandle(char **dir, char *input) {
    if (*dir == NULL || (strcmp(*dir, "-d") != 0 && strcmp(*dir, "-e") != 0)) {
        *dir = guess_direction(input);
    }
}

/**
 * Törli a string elejéről a felesleges szóközöket
 * @param *input String
 */
static void trim_start(char *input) {
    int start = 0;
    int strl = strlen(input);

    while (input[start] == ' ')
        start++;
    for (int i = start; i < strl; i++) {
        input[i-start] = input[i];
    }

    input[strl-start] = '\0';
}

/**
 * Törli a string végéről a felesleges szóközöket
 * @param *input string
 */
static void trim_end(char *input) {
    int end = strlen(input);
    while (end > 0 && input[end-1] == ' ') {
        end--;
    }

    input[end] = '\0';
}

/**
 * Törli a string belsején lévő felesleges (2x+) szóközöket
 * @param *input string
 */
static void trim_middle(char *input) {
    int len = strlen(input);
    bool prev_space = false;
    int current = 0;

    for (int i = 0; i < len; i++) {
        if (input[i] == ' ') {
            if (!prev_space) {
                input[current++] = ' ';
                prev_space = true;
            }
        } else {
            input[current++] = input[i];
            prev_space = false;
        }
    }
    input[current] = '\0';
}

/**
 * Egy string elejéről, végéről és közepéről levágja a felesleges, vagy ismételt szóközöket.
 * @param *input A módosítani kívánt stirng
 */
void remove_redundant_whitespaces(char *input) {
    trim_start(input);
    trim_end(input);
    trim_middle(input);

}

// Eredetileg ezzel lett volna vizsálva a morse.txt, de átraktam az ellenőrzéseket a create_tree meg a fordító függvényekbe, egyrészt azért, hogy ne kelljen 2x beolvasni a filet (egyszer itt és egyszer a create_tree-ben), másrészt túl nagy és komplikált lett volna a függvény.

/**
 * Ellenőrzi, hogy a morse.txt helyesen van-e megírva megadott CLI flag (és a dokumentáció szabályai) alapján.
 * @param *f A vizsgálandó filera mutató pointer.
 * @param *flag A fordítás iránya megadott flag formátumban.
 * @return 1, ha a morse.txt tartalma helyesen van megírva, 0, ha hibás.
 */
/*
bool morse_txt_check(FILE *f) {
    char sor[100];

    char character[50];
    char combination[50];
    
    int sorc = 1;

    while (fgets(sor, 100, f)) {
        character[0] = '\0';
        combination[0] = '\0';
        sscanf(sor, "%[^:]:%s", character, combination);
        if (strlen(character) > 1) {
            printf("Hibás a morse.txt tartalma!\n");
            printf("Itt: %d. %s", sorc, sor);
            printf("A kettőspont előtti helyen csak egy darab character szerepelhet!\n");
            return false;
        }
        else if (strlen(character) < 1) {
            printf("Hibás a morse.txt tartalma!\n");
            printf("Itt: %d. %s", sorc, sor);
            printf("A kettőspont előtt kell lennie egy darab characternek!\n");
            return false;
        } else if (strlen(combination) < 1) {
            printf("Hibás a morse.txt tartalma!\n");
            printf("Itt: %d. %s", sorc, sor);
            printf("A kettőspont után kell lennie legalább egy darab . vagy - characternek!\n");
            return false;
        }
        sorc++;
    }
    return true;
}
*/

/**
 * Ellenőrzi, hogy egy paraméterekből alkotott sor meg-e felelne a morse.txt helyes szintaxisának.
 * @param linec (Line Count) A vizsgált sor száma a txt-ben. Hibakimenetre kell.
 * @param *character A kettőspont előtt lévő character, vagy characterek.
 * @param *combination A kettőspont után lévő tartalom.
 * @return true, ha megfelel a szintaxis, azaz *character csak egy darab character és *combination csak pont és kötőjelekből áll, vagy false, ha a feltételek közül valami nem lenne jó.
 */
bool check(int linec, char *character, char *combination) {
    if (strlen(character) > 1 || strlen(character) < 1) {
        printf("Hibas a morse.txt tartalma!\n");
        printf("Itt: %d. '%s:%s'\n", linec, character, combination);
        printf("A kettospont elotti helyen szigoruan egy darab karakternek kell szerepelnie!\n");
        return false;
    } else if (strlen(combination) < 1) {
        printf("Hibas a morse.txt tartalma!\n");
        printf("Itt: %d. '%s:%s'\n", linec, character, combination);
        printf("A kettospont utan kell lennie legalabb egy darab . vagy - karakternek!\n");
        return false;
    } else if (character[0] == ' ') {
        printf("Hibas a morse.txt tartalma!\n");
        printf("Itt: %d. '%s:%s'\n", linec, character, combination);
        printf("A szokoznek nem lehet morze megfeleloje!\n");
        return false;
    } else {
        for (int i = 0; combination[i] != '\0'; i++) {
            if (combination[i] != '.' && combination[i] != '-') {
                printf("Hibas a morse.txt tartalma!\n");
                printf("Itt: %d. '%s:%s'\n", linec, character, combination);
                printf("A morze megfelelo csak . es - karakterekbol allhat!\n");
                return false;
            }
        }
    }
    return true;
}
#include <stdio.h>
#include <stdbool.h>

#include "debugmalloc.h"
#include "config.h"
#include "binarytree.h"
#include "translate.h"

/**
 * Ellenőrzi a helyes bemenetet a bemenetek darabszámával és argumentumaival
 * @param argc Bemenetek darabszáma
 * @param argv Argumentumok
 */
static bool argcheck(int argc, char **argv) {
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
static void dirhandle(char **dir, char *input) {
	if (*dir == NULL || (strcmp(*dir, "-d") != 0 && strcmp(*dir, "-e") != 0)) {
		*dir = guess_direction(input);
	}
}

/**
 * Kezeli a fordítást és sikeres fordítás alapján ad vissza bool értéket
 * @param *input A fordítani kívánt string
 * @param *dir A fordítási irány
 * @param *root Bináris fa
 * @return true, ha sikeresen fordított és false, ha sikertelen
 */
static bool translate(char *input, char *dir, Tree *root) {
	char *guessed_dir = guess_direction(input);
	if (strcmp(dir, "-d") == 0 && strcmp(guessed_dir, "-d") == 0) {
		bool success = morse_to_ascii(input, root);
		if (!success) {
			return false;
		}
	} else if (strcmp(dir, "-d") == 0 && strcmp(guessed_dir, "-d") != 0) {
		printf("ASCII szöveget nem lehet dekódolni!\n");
		return false;
	} else {
		bool success = ascii_to_morse(input, root);
		if (!success) {
			return false;
		}
	}
	return true;
}

int main(int argc, char **argv) {

	// Input check
	if (!argcheck(argc, argv)) {
		// HIBAKIMENET 3: Nincs input
		return 3;
	}

	// Filebeolvasás + ellenőzés, hogy létezik-e a file
	FILE *f = NULL;
	if (attempt_file_open("morse.txt", &f)) {
		
		// Irány check
		char *dir = argv[2];
		dirhandle(&dir, argv[1]);

		// binary tree elkeszítés
		Tree *tree = create_morse_tree(f);
		if (tree == NULL) {
			// HIBAKIMENET 4: Hibás morse.txt
			// Hibaüzenet a függvényben van kiírva.
			fclose(f);
			return 4;
		}
		
		if (!translate(argv[1], dir, tree)) {
			free_tree(tree);
			fclose(f);
			// HIBAKIMENET 2: Hibás a fordítás
			return 2;
		}
		
		free_tree(tree);

		fclose(f);
	} else {
		// HIBAKIMEKET 1: Nem létezik a file
		printf("[!] Nem létezik morse.txt file!\n");
		return 1;
	}

	return 0;
}

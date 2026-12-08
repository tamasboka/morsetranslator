#include <stdio.h>
#include <stdbool.h>

#include "debugmalloc.h"
#include "config.h"
#include "binarytree.h"
#include "translate.h"

int main(int argc, char **argv) {

	// Input check
	if (!argcheck(argc, argv)) {
		// HIBAKIMENET 3: Nincs input
		return 3;
	}

	remove_redundant_whitespaces(argv[1]);
	if (argv[1][0] == '\0') {
		printf("[!] A bemenet csupa whitespace karakterekbol all!\n");
		return 5;
	}

	// !! Ezen a ponton minden input ok !!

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
		printf("[!] Nem letezik morse.txt file!\n");
		return 1;
	}

	return 0;
}

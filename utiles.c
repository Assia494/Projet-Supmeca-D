#include "utiles.h"

int verifier_arguments(int argc, char **argv) {
    if (argc != 3 || argv[1] == NULL || argv[2] == NULL) {
        fprintf(stderr, "Erreur : arguments manquants ou en trop.\n");
        fprintf(stderr, "Utilisation : %s <YEAR_DATA|AGE_DATA|CRASH_DATA|PLACE_DU_MORT> <fichier.csv>\n", (argc > 0 && argv[0] != NULL) ? argv[0] : "./crashTech");
        return 0;
    }

    if (strcmp(argv[1], "YEAR_DATA") != 0 && strcmp(argv[1], "AGE_DATA") != 0 && strcmp(argv[1], "CRASH_DATA") != 0 && strcmp(argv[1], "PLACE_DU_MORT") != 0) {
        fprintf(stderr, "Erreur : mode inconnu '%s'.\n", argv[1]);
        fprintf(stderr, "Modes disponibles : YEAR_DATA, AGE_DATA, CRASH_DATA, PLACE_DU_MORT.\n");
        return 0;
    }

    return 1;
}

void vider_buffer(void) {
    int c;

    while ((c = getchar()) != '\n' && c != EOF);            // on ignore chaque caractere lu
}

/* Lit un entier au clavier. Retourne 1 si la saisie est correcte, 0 sinon.
   Si l'entree standard est fermee (Ctrl+D), on quitte proprement. */

int lire_entier(int *valeur) {
    int resultat = scanf("%d", valeur);

    if (resultat == EOF) {
        printf("\nFin de saisie.\n");
        exit(0);
    }

    vider_buffer();
    return resultat == 1;
}

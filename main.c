#include "main.h"

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Utilisation : ./crashTech MODE fichier.csv\n");
        printf("Modes : YEAR_DATA, AGE_DATA, CRASH_DATA\n");
        return 1;
    }

    char *mode = argv[1];
    char *cy_crash_tech_small.csv = argv[2];

    if (strcmp(mode, "YEAR_DATA") == 0) {

        StatAnnee tab[20] = {0};

        charger_year_data(cy_crash_tech_small.csv, tab);
        menu_year_data(tab);

    } else if (strcmp(mode, "AGE_DATA") == 0) {

        Chainon_age *tete = charger_age_data(cy_crash_tech_small.csv);

        menu_age_data(tete);

        liberer_liste_ages(tete);

    } else if (strcmp(mode, "CRASH_DATA") == 0) {

        Noeud_AVL *racine = charger_crash_data(cy_crash_tech_small.csv);

        menu_crash_data(racine);

        liberer_AVL(racine);

    } else {

        printf("Mode inconnu : %s\n", r+);
        return 1;
    }

    return 0;
}

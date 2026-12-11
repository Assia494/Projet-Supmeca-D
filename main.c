#include "main.h"

int main(int argc, char *argv[]) {

    /* Verifie le nombre d'arguments et le nom du mode */
    if (!verifier_arguments(argc, argv)) {
        return 1;
    }

    char *mode = argv[1];
    char *chemin_csv = argv[2];

    if (strcmp(mode, "YEAR_DATA") == 0) {

        StatAnnee tab[NB_ANNEES];              /* tableau statique : une case par annee */

        charger_year_data(chemin_csv, tab);
        menu_year_data(tab);

    } else if (strcmp(mode, "AGE_DATA") == 0) {

        Chainon_age *tete = charger_age_data(chemin_csv);

        menu_age_data(tete);
        liberer_liste_ages(tete);

    } else if (strcmp(mode, "CRASH_DATA") == 0) {

        Noeud_AVL *racine = charger_crash_data(chemin_csv);

        menu_crash_data(racine);
        liberer_AVL(racine);

    } else if (strcmp(mode, "PLACE_DU_MORT") == 0) {

        StatPlaceMort tab[NB_ANNEES];          /* tableau statique : une case par annee */

        charger_place_du_mort(chemin_csv, tab);
        menu_place_du_mort(tab);
    }

    return 0;
}

#include "place_du_mort.h"

/* Lit le fichier et compte, pour chaque annee, les tues
   et les tues qui etaient a la place du passager avant (location = 2) */
void charger_place_du_mort(const char *chemin_csv, StatPlaceMort tab[NB_ANNEES]) {

    FILE *fichier = openFile(chemin_csv);       /* quitte le programme si echec */
    LigneCSV ligne;
    int resultat;

    for (int i = 0; i < NB_ANNEES; i++) {
        tab[i].tues_total = 0;
        tab[i].tues_passager_avant = 0;
    }

    while ((resultat = lire_ligne_csv(fichier, &ligne)) != 0) {

        /* Ligne mal formee : ignoree */
        if (resultat == -1) {
            continue;
        }

        /* En-tete ou annee hors intervalle */
        if (!verif_year(ligne.year, ANNEE_MIN, ANNEE_MAX)) {
            continue;
        }

        /* On ne garde que les personnes tuees */
        if (ligne.severity != TUE) {
            continue;
        }

        int indice = indiceAnnee(ligne.year);

        tab[indice].tues_total++;

        if (ligne.location == PASSAGER_AVANT) {
            tab[indice].tues_passager_avant++;
        }
    }

    fclose(fichier);
}


/* Pourcentage sur toutes les annees */
void afficher_place_du_mort_global(StatPlaceMort tab[NB_ANNEES]) {

    int total = 0;
    int passager_avant = 0;

    /* Particularite de ce mode : contrairement a YEAR_DATA qui affiche
       une seule annee a la fois, on additionne ici les 20 annees
       pour obtenir un pourcentage global */
    for (int i = 0; i < NB_ANNEES; i++) {
        total = total + tab[i].tues_total;
        passager_avant = passager_avant + tab[i].tues_passager_avant;
    }

    printf("\n\033[1;36m");
    printf("=======================================\n");
    printf("   PLACE DU MORT (%d-%d)\n", ANNEE_MIN, ANNEE_MAX);
    printf("=======================================\n");
    printf("\033[0m");

    /* On verifie qu'il y a au moins un tue pour eviter une division par zero */
    if (total == 0) {
        printf("Aucune personne tuee dans le fichier.\n");
        return;
    }

    printf("Nombre total de personnes tuees : %d\n", total);
    printf("Tuees a la place du passager avant : %d\n", passager_avant);
    /* 100.0 (et non 100) force une division a virgule : sinon la division entiere donnerait 0. %.2f affiche 2 decimales et %% affiche le signe % */
    printf("Pourcentage : %.2f%%\n", 100.0 * passager_avant / total);
}


/* Pourcentage pour une annee choisie */
void afficher_place_du_mort_annee(StatPlaceMort tab[NB_ANNEES], int annee) {

    if (!verif_year(annee, ANNEE_MIN, ANNEE_MAX)) {
        printf("Annee invalide (entre %d et %d).\n", ANNEE_MIN, ANNEE_MAX);
        return;
    }

    int indice = indiceAnnee(annee);

    printf("\n===== PLACE DU MORT EN %d =====\n", annee);

    /* Une annee sans tue donnerait une division par zero */
    if (tab[indice].tues_total == 0) {
        printf("Aucune personne tuee cette annee.\n");
        return;
    }

    printf("Nombre de personnes tuees : %d\n", tab[indice].tues_total);
    printf("Tuees a la place du passager avant : %d\n", tab[indice].tues_passager_avant);
    printf("Pourcentage : %.2f%%\n",
           100.0 * tab[indice].tues_passager_avant / tab[indice].tues_total);
}


void menu_place_du_mort(StatPlaceMort tab[NB_ANNEES]) {

    int choix = -1;
    int annee;

    do {
        /* Particularite du menu : le choix 1 n'a pas besoin de saisie
           supplementaire (resultat global), seul le choix 2 demande une annee */
        printf("\n===== MENU PLACE_DU_MORT =====\n");
        printf("1. Pourcentage sur toutes les annees\n");
        printf("2. Pourcentage pour une annee\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (!lire_entier(&choix)) {
            printf("Saisie invalide.\n");
            choix = -1;
            continue;
        }

        if (choix == 1) {
            afficher_place_du_mort_global(tab);
        }

        else if (choix == 2) {
            printf("Annee (%d-%d) : ", ANNEE_MIN, ANNEE_MAX);

            if (!lire_entier(&annee)) {
                printf("Saisie invalide.\n");
            }

            else {
                afficher_place_du_mort_annee(tab, annee);
            }
        }

        else if (choix != 0) {
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}

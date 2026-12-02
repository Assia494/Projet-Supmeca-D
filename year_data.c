#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "csv_parser.h"
#include "initialisation.h"

void charger_year_data(const char *chemin_csv, StatAnnee tab[20]) {

    FILE *fichier = fopen(chemin_csv, "r");

    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier CSV.\n");
        exit(1);
    }

    // Initialisation du tableau
    for (int i = 0; i < 20; i++) {
        tab[i].nb_accidents = 0;
        tab[i].indemnes = 0;
        tab[i].morts = 0;
        tab[i].blesses_graves = 0;
        tab[i].blesses_legers = 0;
    }

    // Tableau dynamique des accidents déjà comptabilisés
    year_collision_id *accidents_vus = NULL;
    int nb_vus = 0;

    LigneCSV ligne;

    int resultat;

    while ((resultat = lire_ligne_csv(fichier, &ligne)) == 1) {

        // Vérification de l'année
        if (!verif_year(ligne.year, 2005, 2024)) {
            continue;
        }

        int indice = indiceAnnee(ligne.year);

        // Recherche de l'accident dans les accidents déjà rencontrés
        int deja_compte = 0;

        for (int i = 0; i < nb_vus; i++) {

            if (accidents_vus[i].year == ligne.year && accidents_vus[i].collision_id == ligne.collision_id) {

                deja_compte = 1;
                break;
            }
        }

        // Si l'accident n'a pas encore été comptabilisé
        if (deja_compte == 0) {

            year_collision_id *temp = realloc(accidents_vus,(nb_vus + 1) * sizeof(year_collision_id));

            if (temp == NULL) {
                free(accidents_vus);
                fclose(fichier);
                exit(1);
            }

            accidents_vus = temp;

            accidents_vus[nb_vus].year = ligne.year;
            accidents_vus[nb_vus].collision_id = ligne.collision_id;

            nb_vus++;

            tab[indice].nb_accidents++;
        }

        // Comptabilisation de chaque victime
        switch (ligne.severity) {

            case INDEMNE:
                tab[indice].indemnes++;
                break;

            case TUE:
                tab[indice].morts++;
                break;

            case BLESSE_GRAVE:
                tab[indice].blesses_graves++;
                break;

            case BLESSE_LEGER:
                tab[indice].blesses_legers++;
                break;
        }
    }

    // Gestion d'une éventuelle erreur de lecture
    if (resultat == -1) {
        printf("Erreur lors de la lecture du fichier CSV.\n");
    }

    free(accidents_vus);

    fclose(fichier);
}



void afficher_stats_annee(StatAnnee tab[20], int annee)
{
    if (!verif_year(annee, 2005, 2024))
    {
        printf("Annee invalide.\n");
        return;
    }

    int indice = indiceAnnee(annee);

    printf("\n\033[1;36m");
    printf("=======================================\n");
    printf("          STATISTIQUES DE L'ANNEE %d\n", annee);
    printf("=======================================\n");
    printf("\033[0m");

    printf("Nombre d'accidents : %d\n", tab[indice].nb_accidents);

    printf("Nombre d'usagers indemnes : %d\n", tab[indice].indemnes);

    printf("Nombre de personnes tuees : %d\n", tab[indice].morts);

    printf("Nombre de blesses graves : %d\n", tab[indice].blesses_graves);

    printf("Nombre de blesses legers : %d\n", tab[indice].blesses_legers);

    printf("**************************************************\n");
}




void afficher_extremes_annees(StatAnnee tab[NB_ANNEES]) {

    int maxA = 0, minA = 0;
    int maxM = 0, minM = 0;
    int maxB = 0, minB = 0;

    int blesses, maxBlesses, minBlesses;

    for (int i = 1; i < NB_ANNEES; i++) {

        // Nombre d'accidents
        if (tab[i].nb_accidents > tab[maxA].nb_accidents) {
            maxA = i;
        }

        if (tab[i].nb_accidents < tab[minA].nb_accidents) {
            minA = i;
        }

        // Nombre de morts
        if (tab[i].morts > tab[maxM].morts) {
            maxM = i;
        }

        if (tab[i].morts < tab[minM].morts) {
            minM = i;
        }

        // Nombre de blesses
        blesses = tab[i].blesses_graves + tab[i].blesses_legers;

        maxBlesses = tab[maxB].blesses_graves + tab[maxB].blesses_legers;
        minBlesses = tab[minB].blesses_graves + tab[minB].blesses_legers;

        if (blesses > maxBlesses) {
            maxB = i;
        }

        if (blesses < minBlesses) {
            minB = i;
        }
    }

    printf("\n===== ANNEES EXTREMES =====\n");

    printf("Accidents : maximum en %d (%d), minimum en %d (%d)\n",
           ANNEE_MIN + maxA, tab[maxA].nb_accidents,
           ANNEE_MIN + minA, tab[minA].nb_accidents);

    printf("Morts : maximum en %d (%d), minimum en %d (%d)\n",
           ANNEE_MIN + maxM, tab[maxM].morts,
           ANNEE_MIN + minM, tab[minM].morts);

    printf("Blesses : maximum en %d (%d), minimum en %d (%d)\n",
           ANNEE_MIN + maxB,
           tab[maxB].blesses_graves + tab[maxB].blesses_legers,
           ANNEE_MIN + minB,
           tab[minB].blesses_graves + tab[minB].blesses_legers);
}



void menu_year_data(StatAnnee tab[NB_ANNEES]) {

    int choix;
    int annee;

    do {
        printf("\n===== MENU YEAR_DATA =====\n");
        printf("1. Consulter une annee\n");
        printf("2. Afficher les extremes\n");
        printf("0. Retour\n");
        printf("Choix : ");

        scanf("%d", &choix);
        vider_buffer();

        if (choix == 1) {

            printf("Annee (2005-2024) : ");
            scanf("%d", &annee);
            vider_buffer();

            afficher_stats_annee(tab, annee);
        }

        else if (choix == 2) {
            afficher_extremes_annees(tab);
        }

        else if (choix != 0) {
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}

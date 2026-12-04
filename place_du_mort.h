#ifndef PLACE_DU_MORT_H
#define PLACE_DU_MORT_H

#include "structures.h"
#include "initialisation.h"
#include "files.h"
#include "utiles.h"

/* Pour chaque annee : nombre total de tues et nombre de tues a la place du passager avant */
typedef struct {
    int tues_total;
    int tues_passager_avant;
} StatPlaceMort;

void charger_place_du_mort(const char *chemin_csv, StatPlaceMort tab[NB_ANNEES]);
void afficher_place_du_mort_global(StatPlaceMort tab[NB_ANNEES]);
void afficher_place_du_mort_annee(StatPlaceMort tab[NB_ANNEES], int annee);
void menu_place_du_mort(StatPlaceMort tab[NB_ANNEES]);

#endif

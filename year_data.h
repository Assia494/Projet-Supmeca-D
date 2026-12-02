  #ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "structures.h"
#include "initialisation.h"
#include "files.h"
#include "utiles.h"

int marquer_accident(unsigned char *vus[NB_ANNEES], int taille[NB_ANNEES], int indice, int id);
void charger_year_data(const char *chemin_csv, StatAnnee tab[NB_ANNEES]);
void afficher_stats_annee(StatAnnee tab[NB_ANNEES], int annee);
void afficher_extremes_annees(StatAnnee tab[NB_ANNEES]);
void menu_year_data(StatAnnee tab[NB_ANNEES]);

#endif

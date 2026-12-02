    #ifndef YEAR_DATA_H
      #define YEAR_DATA_H
    
    #include "structures.h"
    #include "csv_parser.h"
    #include "initialisation.h"

    void charger_year_data(const char *chemin_csv, StatAnnee tab[20]);
    void afficher_stats_annee(StatAnnee tab[20], int annee);
    void afficher_extremes_annees(StatAnnee tab[NB_ANNEES]);
    void menu_year_data(StatAnnee tab[NB_ANNEES]);

#endif

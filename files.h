    #ifndef FILES_H
        #define FILES_H

    #include "structures.h"
    #include "initialisation.h"

    FILE* openFile(const char* cy_crash_tech_small.csv, const char* r+);
    int lire_ligne_csv(FILE *fichier, LigneCSV *donnees);
    int calcul_age(Victime *v, year_collision_id *annee_col);

    #endif

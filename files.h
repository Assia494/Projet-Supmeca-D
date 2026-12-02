    #ifndef FILES_H
        #define FILES_H

    #include "structures.h"
    #include "initialisation.h"

    FILE* openFile(const char* chemin);
    int lire_ligne_csv(FILE *fichier, LigneCSV *donnees);
    int calcul_age(int annee_accident, int annee_naissance);

#endif

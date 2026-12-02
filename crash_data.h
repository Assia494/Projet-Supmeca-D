    #ifndef CRASH_DATA_H
      #define CRASH_DATA_H

    #include "structure.h"
    #include "initialisation.h"

    Victime* creer_victime(LigneCSV ligne);
    Vehicule* creer_vehicule(int vehicule_id, int purpose)
    Victime* ajouter_victime(Victime* tete, LigneCSV ligne);
    Vehicule* trouver_ajouter_vehicule(Vehicule **tete, LigneCSV ligne);
    int hauteur_AVL(Noeud_AVL* noeud);
    int facteur_equilibre(Noeud_AVL* noeud);

#endif

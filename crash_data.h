    #ifndef CRASH_DATA_H
      #define CRASH_DATA_H

    #include "structures.h"
    #include "initialisation.h"

    Victime* creer_victime(LigneCSV ligne);
    Vehicule* creer_vehicule(int vehicule_id, int purpose);
    Victime* ajouter_victime(Victime* tete, LigneCSV ligne);
    Vehicule* trouver_ajouter_vehicule(Vehicule **tete, LigneCSV ligne);
    int hauteur_AVL(Noeud_AVL* noeud);
    int facteur_equilibre(Noeud_AVL* noeud);
    Noeud_AVL* rotation_droite(Noeud_AVL* noeud);
    Noeud_AVL* rotation_gauche(Noeud_AVL* noeud);
    Noeud_AVL* creer_noeud_AVL(unsigned long long cle, LigneCSV ligne);
    Noeud_AVL* equilibrer(Noeud_AVL* noeud, unsign long long  cle);
    Noeud_AVL* insertion_AVL(Noeud_AVL* noeud, unsign long long  cle, LigneCSV ligne, int* hauteur);
    Noeud_AVL* rechercher_accidents(Noeud_AVL* noeud, unsign long long  cle);
    void afficher_details_accidents(Noeud_AVL* noeud,  unsign long long  cle);
    void liberer_victime(Victime** tete);
    void liberer_vehicule(Vehicule** tete);
    void liberer_AVL (Noeud_AVL* noeud);
    void menu_crash_data(Noeud_AVL *racine);

#endif

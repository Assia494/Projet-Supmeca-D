  #ifndef CRASH_DATA_H
    #define CRASH_DATA_H

    #include "structures.h"
    #include "initialisation.h"
    #include "files.h"
    #include "utiles.h"

/* Victimes */
    Victime* creer_victime(LigneCSV ligne);
    Victime* ajouter_victime(Victime* tete, LigneCSV ligne);
    void liberer_victime(Victime* tete);

/* Vehicules */
    Vehicule* creer_vehicule(const char* id, int purpose);
    Vehicule* trouver_ajouter_vehicule(Vehicule** tete, LigneCSV ligne);
    void liberer_vehicule(Vehicule* tete);

/* AVL */
    unsigned long long creer_cle_accident(int annee, int id);
    int hauteur_AVL(Noeud_AVL* n);
    int facteur_equilibre(Noeud_AVL* n);
    Noeud_AVL* creer_noeud_AVL(unsigned long long cle);
    Noeud_AVL* rotation_droite(Noeud_AVL* y);
    Noeud_AVL* rotation_gauche(Noeud_AVL* x);
    Noeud_AVL* equilibrer(Noeud_AVL* n);
    Noeud_AVL* insertion_AVL(Noeud_AVL* n, unsigned long long cle, LigneCSV ligne);
    Noeud_AVL* rechercher_accident(Noeud_AVL* n, unsigned long long cle);
    void liberer_AVL(Noeud_AVL* n);

/* Mode CRASH_DATA */
    Noeud_AVL* charger_crash_data(const char* chemin_csv);
    void afficher_details_accident(Noeud_AVL* n);
    void menu_crash_data(Noeud_AVL* racine);

#endif

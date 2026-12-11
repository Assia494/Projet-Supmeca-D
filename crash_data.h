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

/* AVL (fonctions du cours) */
unsigned long long creer_cle_accident(int annee, int id);
Noeud_AVL* creer_noeud_AVL(unsigned long long cle);
Noeud_AVL* rotationGauche(Noeud_AVL* a);
Noeud_AVL* rotationDroite(Noeud_AVL* a);
Noeud_AVL* doubleRotationGauche(Noeud_AVL* a);
Noeud_AVL* doubleRotationDroite(Noeud_AVL* a);
Noeud_AVL* equilibrerAVL(Noeud_AVL* a);
Noeud_AVL* insertionAVL(Noeud_AVL* a, unsigned long long cle, LigneCSV ligne, int* h);
Noeud_AVL* rechercher_accident(Noeud_AVL* n, unsigned long long cle);
void liberer_AVL(Noeud_AVL* n);

/* Affichage */
void afficher_trajet(int purpose);
void afficher_gravite(int severity);
void afficher_genre(int gender);
void afficher_usager(int user_type);

/* Mode CRASH_DATA */
Noeud_AVL* charger_crash_data(const char* chemin_csv);
void afficher_details_accident(Noeud_AVL* n);
void menu_crash_data(Noeud_AVL* racine);

#endif

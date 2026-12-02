#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#define TAILLE_LIGNE_MAX 512
#define LARGEUR_MAX_BARRE 30
#define TAILLE_ID_VEHICULE 8      /* ex : "A01", "B02" */
#define NB_ANNEES 20
#define ANNEE_MIN 2005
#define ANNEE_MAX 2024

typedef enum {
    INDEMNE = 1,
    TUE = 2,
    BLESSE_GRAVE = 3,
    BLESSE_LEGER = 4
} Severity;

typedef enum {
    MASCULIN = 1,
    FEMININ = 2
} Genre;

typedef enum {
    NON_RENSEIGNE = 0,
    DOMICILE_TRAVAIL = 1,
    DOMICILE_ECOLE = 2,
    COURSES = 3,
    DEPLACEMENT_PRO = 4,
    LOISIRS = 5,
    AUTRES = 6
} Purpose;

typedef enum {
    CONDUCTEUR = 1,
    PASSAGER = 2,
    PIETON = 3
} User_type;

typedef enum {
    CONDUCTEUR_LOCATION = 1,
    PASSAGER_AVANT = 2,
    PIETON_LOCATION = 10
} Location;

/* Une ligne du fichier CSV */
typedef struct {
    int year;
    int collision_id;
    char vehicule_id[TAILLE_ID_VEHICULE];   /* identifiant alphanumerique */
    int location;
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int purpose;
} LigneCSV;

/* ---------- CRASH_DATA ---------- */
typedef struct victime {
    int user_type;
    int severity;
    int gender;
    int birth_year;
    int location;
    struct victime* suivant;
} Victime;

typedef struct vehicule {
    char vehicule_id[TAILLE_ID_VEHICULE];
    int purpose;
    Victime* victime;
    struct vehicule* suivant;
} Vehicule;

typedef struct noeud_AVL {
    unsigned long long cle_accident;
    Vehicule* vehicule;
    int equilibre;                 /* hauteur(fd) - hauteur(fg) */
    struct noeud_AVL* fg;
    struct noeud_AVL* fd;
} Noeud_AVL;

/* ---------- AGE_DATA ---------- */
typedef struct chainon_age {
    int age;
    int compteurs[3][4];          /* [genre 1..2][type d'usager 1..3] (indice 0 inutilise) */
    struct chainon_age* suivant;
} Chainon_age;

/* ---------- YEAR_DATA ---------- */
typedef struct {
    int nb_accidents;
    int indemnes;
    int morts;
    int blesses_graves;
    int blesses_legers;
} StatAnnee;

#endif

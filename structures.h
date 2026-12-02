#ifndef STRUCTURES_H
   #define STRUCTURES_H

    #include <stdio.h>
    #include <string.h>
    #include <stdlib.h>
    #include <errno.h>

    #define SIZE 20
    #define TAILLE_LIGNE_MAX 512
    #define TAILLE_ID_MAX 32
    #define LARGEUR_MAX_BARRE 30
    #define NB_ANNEES 20
    #define NB_ANNEE_MIN 2005

    typedef struct  {

        int year;
        int collision_id;

    } year_collision_id;

    typedef enum {
        INDEMNE = 1, 
        TUE = 2, 
        BLESSE_GRAVE = 3,
        BLESSE_LEGER = 4
    } Severity;

    typedef enum {
        MASCULIN = 1, 
        FEMININ = 2
    }Genre;

    typedef enum {
        NON_RENSEIGNE = 0,
        DOMICILE_TRAVAIL = 1,
        DOMICILE_ECOLE =2, 
        COURSES = 3,
        DEPLACEMENT_PRO = 4, 
        LOISIRS = 5,
        AUTRES =6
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
    }Location;

    typedef struct victime{
        int user_type;
        int severity;
        int gender;
        int birth_year;
        int location;
        struct victime* suivant;
    } Victime;

    typedef struct vehicule{
        int vehicule_id;
        int purpose;
        struct vehicule* suivant;
        Victime* victime;
    } Vehicule;

    typedef struct accident{
        year_collision_id cle;
        struct accident* fg;
        struct accident* fd;
        Vehicule* tete_vehicule;
    } Accident, *pAccident;

    typedef struct chainon_age {
        int age;
        int compteurs[3][5];
        struct chainon_age* suivant;
    } Chainon_age;

    typedef struct {
        int year;
        int collision_id;
        int vehicule_id;
        int location;
        int user_type;
        int severity;
        int gender;
        int birth_year;
        int purpose;
    } LigneCSV;

    typedef struct noeud_AVL {
        unsigned long long cle_accident;
        Vehicule* vehicule;
        int hauteur;
        struct noeud_AVL* fg;
        struct noeud_AVL* fd;
    } Noeud_AVL;

    typedef struct {
        int nb_accidents;
        int indemnes;
        int morts;
        int blesses_graves;
        int blesses_legers;
    } StatAnnee;

#endif

#include "year_data.h"

/* Marque l'accident (annee, id) comme deja vu.
   Retourne 1 si c'est la premiere fois qu'on le rencontre, 0 sinon.
   Les lignes du fichier peuvent etre melangees : on garde donc, pour chaque
   annee, un tableau de bits ou le bit numero "id" vaut 1 si l'accident a deja
   ete compte. 1 bit par accident = tres peu de memoire (~11 Ko par annee). */
int marquer_accident(unsigned char *vus[NB_ANNEES], int taille[NB_ANNEES],
                     int indice, int id) {
    int octet = id / 8;                                 /* case du tableau contenant le bit */
    unsigned char masque = (unsigned char)(1 << (id % 8));   /* position du bit */

    /* Agrandit le tableau de l'annee si l'id depasse sa taille actuelle */
    if (octet >= taille[indice]) {
        int nouvelle_taille = (octet + 1) * 2;
        unsigned char *temp = realloc(vus[indice], nouvelle_taille);
        exit_if_null_pointer(temp);
        memset(temp + taille[indice], 0, nouvelle_taille - taille[indice]);   /* nouvelles cases a 0 */
        vus[indice] = temp;
        taille[indice] = nouvelle_taille;
    }

    /* Bit deja a 1 : accident deja compte */
    if (vus[indice][octet] & masque) {
        return 0;
    }

    vus[indice][octet] |= masque;       /* on met le bit a 1 */
    return 1;
}


void charger_year_data(const char *chemin_csv, StatAnnee tab[NB_ANNEES]) {

    FILE *fichier = openFile(chemin_csv);       /* quitte le programme si echec */
    LigneCSV ligne;
    int resultat;
   
/* Les lignes du fichier sont melangees : les victimes d'un meme accident ne se suivent pas. On garde donc un bit par accident pour ne le compter
   qu'une seule fois. */
    
    unsigned char *vus[NB_ANNEES];              /* tableau de bits par annee */
    int taille[NB_ANNEES];                      /* taille (en octets) de chaque tableau */

    for (int i = 0; i < NB_ANNEES; i++) {
        tab[i].nb_accidents = 0;
        tab[i].indemnes = 0;
        tab[i].morts = 0;
        tab[i].blesses_graves = 0;
        tab[i].blesses_legers = 0;
        vus[i] = NULL;
        taille[i] = 0;
    }

    while ((resultat = lire_ligne_csv(fichier, &ligne)) != 0) {

        /* Ligne mal formee : ignoree */
        if (resultat == -1) {
            continue;
        }

        /* En-tete ou annee hors intervalle */
        if (!verif_year(ligne.year, ANNEE_MIN, ANNEE_MAX) || ligne.collision_id < 0) {
            continue;
        }

        int indice = indiceAnnee(ligne.year);

        /* Premiere victime rencontree pour cet accident : on compte l'accident */
        if (marquer_accident(vus, taille, indice, ligne.collision_id)) {
            tab[indice].nb_accidents++;
        }

        /* Comptabilisation de chaque victime */
        switch (ligne.severity) {
            case INDEMNE:
                tab[indice].indemnes++;
                break;
            
            case TUE:
                tab[indice].morts++;
                break;
            
            case BLESSE_GRAVE:
                tab[indice].blesses_graves++;
                break;
            
            case BLESSE_LEGER:
                tab[indice].blesses_legers++;
                break;
            
            default:
                break;
        }
    }

    fclose(fichier);

    /* Liberation des tableaux de bits */
    for (int i = 0; i < NB_ANNEES; i++) {
        free(vus[i]);
    }
}


void afficher_stats_annee(StatAnnee tab[NB_ANNEES], int annee) {

    if (!verif_year(annee, ANNEE_MIN, ANNEE_MAX)) {
        printf("Annee invalide (entre %d et %d).\n", ANNEE_MIN, ANNEE_MAX);
        return;
    }

    int indice = indiceAnnee(annee);

    printf("\n\033[1;36m");
    printf("=======================================\n");
    printf("      STATISTIQUES DE L'ANNEE %d\n", annee);
    printf("=======================================\n");
    printf("\033[0m");

    printf("Nombre d'accidents : %d\n", tab[indice].nb_accidents);
    printf("Nombre d'usagers indemnes : %d\n", tab[indice].indemnes);
    printf("Nombre de personnes tuees : %d\n", tab[indice].morts);
    printf("Nombre de blesses graves : %d\n", tab[indice].blesses_graves);
    printf("Nombre de blesses legers : %d\n", tab[indice].blesses_legers);
    printf("**************************************************\n");
}


void afficher_extremes_annees(StatAnnee tab[NB_ANNEES]) {

    int maxA = 0, minA = 0;
    int maxM = 0, minM = 0;
    int maxB = 0, minB = 0;

    for (int i = 1; i < NB_ANNEES; i++) {

        int blesses = tab[i].blesses_graves + tab[i].blesses_legers;
        int maxBlesses = tab[maxB].blesses_graves + tab[maxB].blesses_legers;
        int minBlesses = tab[minB].blesses_graves + tab[minB].blesses_legers;

        if (tab[i].nb_accidents > tab[maxA].nb_accidents) {
            maxA = i;
        }
        
        if (tab[i].nb_accidents < tab[minA].nb_accidents) {
            minA = i;
        }

        if (tab[i].morts > tab[maxM].morts) {
            maxM = i;
        }
        
        if (tab[i].morts < tab[minM].morts) {
            minM = i;
        }

        if (blesses > maxBlesses) {
            maxB = i;
        }
        
        if (blesses < minBlesses) {
            minB = i;
        }
    }

    printf("\n===== ANNEES EXTREMES =====\n");

    printf("Accidents : maximum en %d (%d), minimum en %d (%d)\n",
           ANNEE_MIN + maxA, tab[maxA].nb_accidents,
           ANNEE_MIN + minA, tab[minA].nb_accidents);

    printf("Morts : maximum en %d (%d), minimum en %d (%d)\n",
           ANNEE_MIN + maxM, tab[maxM].morts,
           ANNEE_MIN + minM, tab[minM].morts);

    printf("Blesses : maximum en %d (%d), minimum en %d (%d)\n",
           ANNEE_MIN + maxB, tab[maxB].blesses_graves + tab[maxB].blesses_legers,
           ANNEE_MIN + minB, tab[minB].blesses_graves + tab[minB].blesses_legers);
}


void menu_year_data(StatAnnee tab[NB_ANNEES]) {

    int choix = -1;
    int annee;

    do {
        printf("\n===== MENU YEAR_DATA =====\n");
        printf("1. Consulter une annee\n");
        printf("2. Afficher les extremes\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (!lire_entier(&choix)) {
            printf("Saisie invalide.\n");
            choix = -1;
            continue;
        }

        if (choix == 1) {
            printf("Annee (%d-%d) : ", ANNEE_MIN, ANNEE_MAX);
            
            if (!lire_entier(&annee)) {
                printf("Saisie invalide.\n");
            } 
            
            else {
                afficher_stats_annee(tab, annee);
            }
        } 
        
        else if (choix == 2) {
            afficher_extremes_annees(tab);
        } 
        
        else if (choix != 0) {
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}

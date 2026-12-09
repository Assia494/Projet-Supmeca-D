#include "files.h"

/* Ouvre le fichier passe en argument en lecture. Quitte le programme si echec. */

FILE* openFile(const char* chemin) {
    FILE* fichier = NULL;

    if (chemin == NULL) {
        fprintf(stderr, "Erreur : aucun fichier indique.\n");
        exit(1);
    }

    fichier = fopen(chemin, "r");

    if (fichier == NULL) {
        fprintf(stderr, "Ouverture du fichier '%s' impossible\n", chemin);
        fprintf(stderr, "code d'erreur = %d\n", errno);
        fprintf(stderr, "Message d'erreur = %s\n", strerror(errno));
        exit(1);
    }

    return fichier;
}

/* Lit une ligne du CSV.
   Retourne 1 si la ligne est lue, 0 en fin de fichier, -1 si la ligne est mal formee. */

int lire_ligne_csv(FILE *fichier, LigneCSV *donnees) {
    char buffer[TAILLE_LIGNE_MAX];
    int trouve_ligne = 0;

    if (fichier == NULL || donnees == NULL) {
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fichier) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';           /* suppression du retour a la ligne */

        if (buffer[0] == '\0') {                          /* lignes vides ignorees */
            continue;
        }

        trouve_ligne = 1;
        break;
    }

    if (!trouve_ligne) {
        return 0;
    }

    donnees->year = 0;
    donnees->collision_id = 0;
    donnees->vehicule_id[0] = '\0';
    donnees->location = 0;
    donnees->user_type = 0;
    donnees->severity = 0;
    donnees->gender = 0;
    donnees->birth_year = 0;
    donnees->purpose = -1;

    char *courant = buffer;
    char *debut_colonne;
    int index_colonne = 0;

    while (index_colonne < 9) {

        debut_colonne = courant;

        char *point_virgule = strchr(courant, ';');

        if (point_virgule != NULL) {
            *point_virgule = '\0';
            courant = point_virgule + 1;
        }
        
        else if (index_colonne < 8) {
            return -1;                                     /* il manque des colonnes */
        }

        while (*debut_colonne == ' ' || *debut_colonne == '\t') {
            debut_colonne++;
        }

        switch (index_colonne) {
            case 0: donnees->year = atoi(debut_colonne); 
                break;
            
            case 1: donnees->collision_id = atoi(debut_colonne); 
                break;
            
            case 2:                                     /* copie de la chaine (tronquee si trop longue) */
                strncpy(donnees->vehicule_id, debut_colonne, TAILLE_ID_VEHICULE - 1);
                
                donnees->vehicule_id[TAILLE_ID_VEHICULE - 1] = '\0';
                
                break;
            
            case 3: 
                donnees->location = atoi(debut_colonne); 
                
                break;
            
            case 4: 
                donnees->user_type = atoi(debut_colonne); 
                
                break;
            
            case 5: 
                donnees->severity = atoi(debut_colonne); 
                
                break;
            
            case 6: 
                donnees->gender = atoi(debut_colonne); 
                
                break;
            
            case 7: 
                donnees->birth_year = atoi(debut_colonne); 
                
                break;
            
            case 8:
                if (*debut_colonne == '\0') {
                    donnees->purpose = -1;
                }
                
                else {
                    donnees->purpose = atoi(debut_colonne);
                }
                
                break;
        }

        index_colonne++;
    }

    return 1;
}

/* Retourne l'age lors de l'accident, ou -1 si l'annee de naissance est absente/incoherente */

int calcul_age(int annee_accident, int annee_naissance) {
    int age;

    if (annee_naissance <= 0) {
        return -1;
    }

    age = annee_accident - annee_naissance;

    if (age < 0 || age > 120) {              /* annee de naissance absente ou incoherente */
        return -1;
    }

    return age;
}

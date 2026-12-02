#include "files.h"

FILE* openFile(const char* cy_crash_tech_small.csv, const char* r+) {         //bien verifier files
    FILE* fichier = fopen("cy_crash_tech_small.csv", "r+");
    
    if (fichier == NULL){
      printf("Ouverture du fichier impossible\n");
      printf("code d'erreur = %d \n", errno );
      printf("Message d'erreur = %s \n", strerror(errno) );
      exit(1);
    }

    return fichier; 
}

int lire_ligne_csv(FILE *fichier, LigneCSV *donnees) {
    char buffer[TAILLE_LIGNE_MAX];

    if (fichier == NULL || donnees == NULL) {
        return -1;
    }

  
    int trouve_ligne = 0;

    while (fgets(buffer, sizeof(buffer), fichier) != NULL) {
        /* Suppression du retour à la ligne */
        buffer[strcspn(buffer, "\r\n")] = '\0';

        /* Ignorer les lignes vides */
        if (buffer[0] == '\0') {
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
    donnees->vehicule_id = 0;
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
            return -1;
        }

        
        while (*debut_colonne == ' ' || *debut_colonne == '\t') {
            debut_colonne++;
        }

        
        switch (index_colonne) {
            case 0:
                donnees->year = atoi(debut_colonne);
                break;

            case 1:
                donnees->collision_id = atoi(debut_colonne);
                break;

            case 2:
                donnees->vehicule_id = atoi(debut_colonne);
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

int calcul_age(Victime *v, year_collision_id *annee_col){
    exit_if_null_pointer(v);
    exit_if_null_pointer(annee_col);
    return annee_col->year - v->birth_year;
}

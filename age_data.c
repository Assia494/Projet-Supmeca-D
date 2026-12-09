
#include "age_data.h"

Chainon_age *creer_chainon_age(int age) {
    Chainon_age *nouveau = malloc(sizeof(Chainon_age));
    exit_if_null_pointer(nouveau);

    nouveau->age = age;
    memset(nouveau->compteurs, 0, sizeof(nouveau->compteurs));   /* tous les compteurs a 0 */
    nouveau->suivant = NULL;

    return nouveau;
}

void liberer_liste_ages(Chainon_age* tete) {
    Chainon_age* courant = tete;
    Chainon_age* suivant = NULL;

    while (courant != NULL) {
        suivant = courant->suivant;
        free(courant);
        courant = suivant;
    }
}

/* Insere l'age dans la liste triee (s'il n'existe pas) puis met a jour ses compteurs */
Chainon_age* inserer_ou_maj_age(Chainon_age *tete, LigneCSV ligne) {
    int age = calcul_age(ligne.year, ligne.birth_year);
    Chainon_age **ptete = &tete;

    if (age < 0) {                                  /* annee de naissance absente ou incoherente */
        return tete;
    }

    /* On avance jusqu'au premier chainon dont l'age est >= age */
    while (*ptete != NULL && (*ptete)->age < age) {
        ptete = &(*ptete)->suivant;
    }

    /* L'age n'existe pas encore : on cree le chainon a cette place */
    if (*ptete == NULL || (*ptete)->age != age) {
        Chainon_age *nouveau = creer_chainon_age(age);
        nouveau->suivant = *ptete;
        *ptete = nouveau;
    }

    /* *ptete pointe maintenant sur le chainon de cet age */
    if ((ligne.gender == MASCULIN || ligne.gender == FEMININ) &&
        (ligne.user_type >= CONDUCTEUR && ligne.user_type <= PIETON)) {
        (*ptete)->compteurs[ligne.gender][ligne.user_type]++;
    }

    return tete;
}


Chainon_age* charger_age_data(const char *chemin_csv) {
    FILE *fichier = openFile(chemin_csv);      /* quitte le programme si echec */
    Chainon_age *tete = NULL;
    LigneCSV ligne;
    int resultat = 0;

    while ((resultat = lire_ligne_csv(fichier, &ligne)) != 0) {

        /* Ligne mal formee : on l'ignore et on continue */
        if (resultat == -1) {
            continue;
        }

        /* Ignore les lignes hors intervalle (dont l'en-tete, lu avec year = 0) */
        if (!verif_year(ligne.year, ANNEE_MIN, ANNEE_MAX)) {
            continue;
        }

        tete = inserer_ou_maj_age(tete, ligne);
    }

    fclose(fichier);
    return tete;
}


void afficher_pyramide_ages(Chainon_age *tete, int filtre_genre, int filtre_usager) {
    // debut de la liste chaînée des âges, selectionne homme/femme/tlm, selectionne conducteur/pieton/passager/tlm

    int afficher_hommes = (filtre_genre == 0 || filtre_genre == MASCULIN);
    // Si le filtre est égal à 0 (donc tous les genres) OU s'il est égal à MASCULIN, alors afficher_hommes vaut 1

    int afficher_femmes = (filtre_genre == 0 || filtre_genre == FEMININ);

    int nb_hommes, nb_femmes;
    int total_victimes_retenues = 0;
    int effectif_max = 0;
    Chainon_age *maillon;

    if (tete == NULL) {
        printf("Aucune donnee a afficher car liste vide.\n");
        return;
    }

    // 1er passage : calcule total des victimes retenues et plus grand effectif (effectif_max)
    for (maillon = tete; maillon != NULL; maillon = maillon->suivant) {
        nb_hommes = 0;
        nb_femmes = 0;

        for (int type_usager = CONDUCTEUR; type_usager <= PIETON; type_usager++) {
            if (filtre_usager == 0 || filtre_usager == type_usager) {
                // si filtre_usager == 0 -> on veut tous les usagers sinon on conserve que le type usager correspondant

                if (afficher_hommes) {
                    nb_hommes += maillon->compteurs[MASCULIN][type_usager];
                }

                // on additionne les compteurs des types d'usagers qui sont retenus par le filtre
                if (afficher_femmes) {
                    nb_femmes += maillon->compteurs[FEMININ][type_usager];
                }
            }
        }

        total_victimes_retenues += nb_hommes + nb_femmes;
        // servira à calculer les pourcentages dans la pyramide

        if (nb_hommes > effectif_max) {
            effectif_max = nb_hommes;
        }

        // on compare nos effectifs avec nos max actuels, on remplace le max si l'effectif est plus grand
        if (nb_femmes > effectif_max) {
            effectif_max = nb_femmes;
        }
    }

    if (total_victimes_retenues == 0) {
        // aucune victime ne correspond aux filtres sélectionnés
        printf("Aucune victime ne correspond a ces filtres.\n");
        return;
    }

    

    printf("\n\033[1;36m");
    printf("                =======================================\n");
    printf("                          PYRAMIDE DES AGES\n");
    printf("                =======================================\n");
    printf("\033[0m");

    if (filtre_genre == MASCULIN) {
        printf("Genre : hommes\n");
    }
    
	else if (filtre_genre == FEMININ) {
        printf("Genre : femmes\n");
    }
    
	else {
        printf("Genre : tous\n");
    }

    if (filtre_usager == CONDUCTEUR) {
        printf("Usager : conducteurs\n");
    }
    
	else if (filtre_usager == PASSAGER) {
        printf("Usager : passagers\n");
    }
    
	else if (filtre_usager == PIETON) {
        printf("Usager : piétons\n");
    }
    
	else {
        printf("Usager : tous\n");
    }

    printf("Victimes retenues : %d\n\n", total_victimes_retenues);

    printf("%7s%-*s Age %-*s\n", "", LARGEUR_MAX_BARRE, "HOMMES", LARGEUR_MAX_BARRE, "FEMMES");

    /* ---- 2e passage : une ligne par age ---- */
    // On fait 2 passages car on ne peut pas savoir dès le premier lequel est le plus grand :
    // 1er passage calcule les totaux et trouve la valeur maximale pour calibrer les barres
    // et le 2e affiche réellement la pyramide

    for (maillon = tete; maillon != NULL; maillon = maillon->suivant) {
        nb_hommes = 0;
        nb_femmes = 0;

        for (int type_usager = CONDUCTEUR; type_usager <= PIETON; type_usager++) {
            if (filtre_usager == 0 || filtre_usager == type_usager) {

                if (afficher_hommes) {
                    nb_hommes += maillon->compteurs[MASCULIN][type_usager];
                }

                if (afficher_femmes) {
                    nb_femmes += maillon->compteurs[FEMININ][type_usager];
                }
            }
        }

        if (nb_hommes == 0 && nb_femmes == 0) {
            continue;
            // sauter les âges sans victimes, c'est-à-dire abandonner le traitement du maillon présent pour passer au suivant
        }

        double pourcentage_hommes = 100.0 * nb_hommes / total_victimes_retenues;
        double pourcentage_femmes = 100.0 * nb_femmes / total_victimes_retenues;

        // calcul des pourcentages par rapport au total général retenu, pas par rapport au total des hommes ou des femmes séparément

        int longueur_barre_hommes = nb_hommes * LARGEUR_MAX_BARRE / effectif_max;
        int longueur_barre_femmes = nb_femmes * LARGEUR_MAX_BARRE / effectif_max;

        // permet de calculer la longueur de la barre (le max a 30 #, on calcule par proportionnalité)

        if (nb_hommes > 0 && longueur_barre_hommes == 0) {
            longueur_barre_hommes = 1;
        }

        // Si l'effectif est supérieur à zéro, mais que la longueur calculée est zéro, on lui donne une longueur de 1

        if (nb_femmes > 0 && longueur_barre_femmes == 0) {
            longueur_barre_femmes = 1;
        }

        // Afficher les hommes à gauche
        printf("%5.2f%% ", pourcentage_hommes);
        // %.2f affiche 2 chiffres après la virgule, %% affiche le symbole %

        printf("%*s", LARGEUR_MAX_BARRE - longueur_barre_hommes, "");
        // sert à placer des espaces avant la barre, afin que la barre des hommes soit alignée vers le centre.

        for (int i = 0; i < longueur_barre_hommes; i++) {
            putchar('#');
        }

        // Age au centre
        printf(" %3d ", maillon->age);
        // %3d : réserve une largeur de 3 caractères pour l'entier pour de mieux aligner les âges

        // Côté femmes : barre, espaces de remplissage, puis pourcentage
        
		for (int i = 0; i < longueur_barre_femmes; i++) {
            putchar('#');
        }

        printf("%*s", LARGEUR_MAX_BARRE - longueur_barre_femmes, "");

        printf(" %5.2f%%\n", pourcentage_femmes);
        /* affiche un nombre à virgule flottante
           (float ou double) avec 2 chiffres après la virgule,
           sur une largeur minimale totale de 5 caractères
           (espaces ajoutés à gauche si le nombre est plus court, point décimal compris). */
    }

}

/* Affiche le nombre de victimes par tranche d'age
Parcourt la liste des ages et additionne les compteurs de chaque age dans la case de sa tranche. */
void afficher_tranches_ages(Chainon_age *tete) {

    /* Nom de chaque tranche : labels[k] est le nom de la tranche numero k */
    char *tranche[5] = {
        "0-17 ans",
        "18-24 ans",
        "25-39 ans",
        "40-59 ans",
        "60 ans et +"
    };

    /* total[k] : nombre de victimes dans la tranche numero k (tout a 0 au depart) */
    int total[5] = {0};

    Chainon_age *p = tete;

    while (p != NULL) {

        int k;    /* numero de la tranche (0 a 4) */

        if (p->age < 18) {
            k = 0;
        }
        else if (p->age < 25) {
            k = 1;
        }
        else if (p->age < 40) {
            k = 2;
        }
        else if (p->age < 60) {
            k = 3;
        }
        else {
            k = 4;
        }

        /* On ajoute toutes les victimes de cet age a sa tranche :
           g = genre (1 homme, 2 femme), u = type d'usager (1 conducteur, 2 passager, 3 pieton) */
        for (int g = 1; g <= 2; g++) {
            for (int u = 1; u <= 3; u++) {
                total[k] = total[k] + p->compteurs[g][u];
            }
        }

        p = p->suivant;    /* age suivant dans la liste */
    }

    printf("\n===== VICTIMES PAR TRANCHES D'AGE =====\n");

    /* Affichage : une ligne par tranche */
    for (int k = 0; k < 5; k++) {
        printf("%s : %d victimes\n", labels[k], total[k]);
    }
}

void menu_age_data(Chainon_age *tete) {

    int choix = -1, genre, usager;

    do {
		printf("\n\033[1;36m");
        printf("\n===== MENU AGE_DATA =====\n");
		printf("\033[0m");
        printf("1. Pyramide des ages\n");
        printf("2. Tranches d'age\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (!lire_entier(&choix)) {
            printf("Saisie invalide.\n");
            choix = -1;
            continue;
        }

        if (choix == 1) {

            printf("Genre : \n [0] tous\n [1] hommes\n [2] femmes  \n");

            if (!lire_entier(&genre) || genre < 0 || genre > 2) {
                printf("Genre invalide.\n");
            }
            
			else {
                printf("Usager : \n [0] tous\n [1] conducteur\n [2] passager\n [3] pieton  \n");

                if (!lire_entier(&usager) || usager < 0 || usager > 3) {
                    printf("Type d'usager invalide.\n");
                }
                else {
                    afficher_pyramide_ages(tete, genre, usager);
                }
            }
        }
       
		else if (choix == 2) {
            afficher_tranches_ages(tete);
        }
        
		else if (choix != 0) {
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}

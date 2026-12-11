
#include "crash_data.h"


Victime* creer_victime(LigneCSV ligne) {
    Victime* v = malloc(sizeof(Victime));

    if (v == NULL) {
        fprintf(stderr, "Erreur allocation victime\n");
        exit(EXIT_FAILURE);
    }

    v->user_type = ligne.user_type;
    v->severity = ligne.severity;
    v->gender = ligne.gender;
    v->birth_year = ligne.birth_year;
    v->location = ligne.location;
    v->suivant = NULL;

    return v;
}


Victime* ajouter_victime(Victime* tete, LigneCSV ligne) {
    Victime* v = creer_victime(ligne);
    v->suivant = tete;

    return v;
}


void liberer_victime(Victime* tete) {
    while (tete != NULL) {
        Victime* suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}



Vehicule* creer_vehicule(const char* id, int purpose) {
    Vehicule* v = malloc(sizeof(Vehicule));

    if (v == NULL) {
        fprintf(stderr, "Erreur allocation vehicule\n");
        exit(EXIT_FAILURE);
    }

    strncpy(v->vehicule_id, id, TAILLE_ID_VEHICULE - 1);
    v->vehicule_id[TAILLE_ID_VEHICULE - 1] = '\0';
    v->purpose = purpose;
    v->victime = NULL;
    v->suivant = NULL;

    return v;
}


Vehicule* trouver_ajouter_vehicule(Vehicule** tete, LigneCSV ligne) {
    Vehicule* courant = *tete;

    while (courant != NULL) {

        if (strcmp(courant->vehicule_id, ligne.vehicule_id) == 0) {
            courant->victime = ajouter_victime(courant->victime, ligne);
            return courant;
        }

        courant = courant->suivant;
    }

    Vehicule* nouveau = creer_vehicule(ligne.vehicule_id, ligne.purpose);
    nouveau->victime = ajouter_victime(NULL, ligne);
    nouveau->suivant = *tete;
    *tete = nouveau;

    return nouveau;
}


void liberer_vehicule(Vehicule* tete) {
    while (tete != NULL) {
        Vehicule* suivant = tete->suivant;
        liberer_victime(tete->victime);
        free(tete);
        tete = suivant;
    }
}



unsigned long long creer_cle_accident(int annee, int id) {
    return ((unsigned long long)(unsigned int)annee << 32)
           | (unsigned int)id;
}



/* ============================================================
   AVL (d'apres le cours Info3 - AVL)
   equilibre = hauteur sous-arbre droit - hauteur sous-arbre gauche
   ============================================================ */

/* Cree un noeud : pas de fils, donc equilibre = 0 */
Noeud_AVL* creer_noeud_AVL(unsigned long long cle) {
    Noeud_AVL* n = malloc(sizeof(Noeud_AVL));
    exit_if_null_pointer(n);

    n->cle_accident = cle;
    n->vehicule = NULL;
    n->equilibre = 0;
    n->fg = NULL;
    n->fd = NULL;

    return n;
}


/* Rotation simple a gauche : le fils droit (pivot) remonte */
Noeud_AVL* rotationGauche(Noeud_AVL* a) {
    Noeud_AVL* pivot;
    int eq_a, eq_p;

    pivot = a->fd;
    a->fd = pivot->fg;
    pivot->fg = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - max_val_2(eq_p, 0) - 1;
    pivot->equilibre = min_val_3(eq_a - 2, eq_a + eq_p - 2, eq_p - 1);

    a = pivot;

    return a;
}


/* Rotation simple a droite : le fils gauche (pivot) remonte */
Noeud_AVL* rotationDroite(Noeud_AVL* a) {
    Noeud_AVL* pivot;
    int eq_a, eq_p;

    pivot = a->fg;
    a->fg = pivot->fd;
    pivot->fd = a;

    eq_a = a->equilibre;
    eq_p = pivot->equilibre;

    a->equilibre = eq_a - min_val_2(eq_p, 0) + 1;
    pivot->equilibre = max_val_3(eq_a + 2, eq_a + eq_p + 2, eq_p + 1);

    a = pivot;

    return a;
}


/* Double rotation gauche : rotation droite du fils droit, puis rotation gauche */
Noeud_AVL* doubleRotationGauche(Noeud_AVL* a) {
    a->fd = rotationDroite(a->fd);

    return rotationGauche(a);
}


/* Double rotation droite : rotation gauche du fils gauche, puis rotation droite */
Noeud_AVL* doubleRotationDroite(Noeud_AVL* a) {
    a->fg = rotationGauche(a->fg);

    return rotationDroite(a);
}


/* Choisit la rotation selon l'equilibre du noeud et de son fils */
Noeud_AVL* equilibrerAVL(Noeud_AVL* a) {

    if (a->equilibre >= 2) {
        /* sous-arbre droit plus profond */

        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        }
        else {
            return doubleRotationGauche(a);
        }
    }

    else if (a->equilibre <= -2) {
        /* sous-arbre gauche plus profond */

        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        }
        else {
            return doubleRotationDroite(a);
        }
    }

    return a;
}


/* Insere la ligne dans l'AVL.
   h : difference d'equilibre (1 si la hauteur du sous-arbre a augmente, 0 sinon) */
Noeud_AVL* insertionAVL(Noeud_AVL* a, unsigned long long cle, LigneCSV ligne, int* h) {

    if (a == NULL) {
        /* nouvel accident */

        *h = 1;
        a = creer_noeud_AVL(cle);
        trouver_ajouter_vehicule(&a->vehicule, ligne);

        return a;
    }

    else if (cle < a->cle_accident) {

        a->fg = insertionAVL(a->fg, cle, ligne, h);
        *h = -*h;
        /* difference de -1 si on insere a gauche */
    }

    else if (cle > a->cle_accident) {

        a->fd = insertionAVL(a->fd, cle, ligne, h);
    }

    else {
        /* accident deja present : on ajoute la victime */

        trouver_ajouter_vehicule(&a->vehicule, ligne);
        *h = 0;

        return a;
    }

    if (*h != 0) {
        /* s'il y a changement... */

        a->equilibre = a->equilibre + *h;
        /* ... mise a jour de l'equilibre */

        a = equilibrerAVL(a);

        if (a->equilibre == 0) {
            /* arbre de nouveau equilibre : */

            *h = 0;
            /* ses ancetres ne changent pas */
        }
        else {
            *h = 1;
        }
    }

    return a;
}



Noeud_AVL* rechercher_accident(Noeud_AVL* n, unsigned long long cle) {

    if (n == NULL || n->cle_accident == cle) {
        return n;
    }

    if (cle < n->cle_accident) {
        return rechercher_accident(n->fg, cle);
    }

    return rechercher_accident(n->fd, cle);
}



Noeud_AVL* charger_crash_data(const char* chemin_csv) {
    FILE* fichier = openFile(chemin_csv);
    /* quitte le programme si echec */

    Noeud_AVL* racine = NULL;
    LigneCSV ligne;
    int resultat;

    while ((resultat = lire_ligne_csv(fichier, &ligne)) != 0) {

        if (resultat == -1) {
            /* ligne mal formee : ignoree */
            continue;
        }

        if (!verif_year(ligne.year, ANNEE_MIN, ANNEE_MAX) ||
            ligne.collision_id < 0 || ligne.vehicule_id[0] == '\0') {

            continue;
        }

        unsigned long long cle = creer_cle_accident(ligne.year, ligne.collision_id);

        int h = 0;

        racine = insertionAVL(racine, cle, ligne, &h);
    }

    fclose(fichier);

    return racine;
}



/* Fonctions d'affichage : affichent le texte correspondant a un code */
void afficher_trajet(int purpose) {

    switch (purpose) {

        case 1: {
            printf("Domicile - travail");
            break;
        }

        case 2: {
            printf("Domicile - ecole");
            break;
        }

        case 3: {
            printf("Courses");
            break;
        }

        case 4: {
            printf("Deplacement professionnel");
            break;
        }

        case 5: {
            printf("Loisirs");
            break;
        }

        default: {
            if (purpose >= 6) {
                printf("Autre");
            }
            
            else {
                printf("Non renseigne");
            }

            break;
        }
    }
}


void afficher_gravite(int severity) {

    switch (severity) {

        case INDEMNE: {
            printf("Indemne");
            break;
        }

        case TUE: {
            printf("Tue");
            break;
        }

        case BLESSE_GRAVE: {
            printf("Blesse grave");
            break;
        }

        case BLESSE_LEGER: {
            printf("Blesse leger");
            break;
        }

        default: {
            printf("Inconnue");
            break;
        }
    }
}


/* %-10s : texte aligne a gauche sur 10 caracteres pour former des colonnes */
void afficher_genre(int gender) {

    if (gender == MASCULIN) {
        printf("%-10s", "Homme");
    }

    else if (gender == FEMININ) {
        printf("%-10s", "Femme");
    }

    else {
        printf("%-10s", "Non releve");
    }
}


void afficher_usager(int user_type) {

    if (user_type == CONDUCTEUR) {
        printf("%-10s", "Conducteur");
    }

    else if (user_type == PASSAGER) {
        printf("%-10s", "Passager");
    }

    else if (user_type == PIETON) {
        printf("%-10s", "Pieton");
    }

    else {
        printf("%-10s", "Inconnu");
    }
}



void afficher_details_accident(Noeud_AVL* n) {

    if (n == NULL) {
        printf("Aucun accident ne correspond a cette recherche.\n");
        return;
    }

    int annee = (int)(n->cle_accident >> 32);

    printf("\n\033[1;36m");
    printf("=======================================\n");
    printf("   ACCIDENT %08u - ANNEE %d\n", (unsigned int)n->cle_accident, annee);
    printf("=======================================\n");
    printf("\033[0m");

    for (Vehicule* v = n->vehicule; v != NULL; v = v->suivant) {

        printf("\nVehicule %s | Trajet : ", v->vehicule_id);
        afficher_trajet(v->purpose);
        printf("\n");

        for (Victime* p = v->victime; p != NULL; p = p->suivant) {

            int age = calcul_age(annee, p->birth_year);

            printf("  - ");
            afficher_usager(p->user_type);

            if (age >= 0) {
                printf(" | %3d ans | ", age);
            }

            else {
                printf(" | age ?   | ");
            }

            afficher_genre(p->gender);
            printf(" | ");
            afficher_gravite(p->severity);
            printf("\n");
        }
    }
}



void menu_crash_data(Noeud_AVL* racine) {

    int choix = -1, annee, id;

    do {
        printf("\n===== MENU CRASH_DATA =====\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");
        printf("Choix : ");

        if (!lire_entier(&choix)) {
            printf("Saisie invalide.\n");
            choix = -1;
            continue;
        }

        if (choix == 1) {

            printf("Annee (%d-%d) : ", ANNEE_MIN, ANNEE_MAX);

            if (!lire_entier(&annee) || !verif_year(annee, ANNEE_MIN, ANNEE_MAX)) {
                printf("Annee invalide.\n");
                continue;
            }

            printf("Identifiant de l'accident (collision_id) : ");

            if (!lire_entier(&id) || id < 0) {
                printf("Identifiant invalide.\n");
                continue;
            }

            afficher_details_accident(
                rechercher_accident(racine, creer_cle_accident(annee, id))
            );
        }

        else if (choix != 0) {
            printf("Choix invalide.\n");
        }

    } while (choix != 0);
}



void liberer_AVL(Noeud_AVL* n) {

    if (n == NULL) {
        return;
    }

    liberer_AVL(n->fg);
    liberer_AVL(n->fd);
    liberer_vehicule(n->vehicule);
    free(n);
}

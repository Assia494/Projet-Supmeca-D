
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



Vehicule* creer_vehicule(int id, int purpose) {
    Vehicule* v = malloc(sizeof(Vehicule));

    if (v == NULL) {
        fprintf(stderr, "Erreur allocation vehicule\n");
        exit(EXIT_FAILURE);
    }

    v->vehicule_id = id;
    v->purpose = purpose;
    v->victime = NULL;
    v->suivant = NULL;

    return v;
}

Vehicule* trouver_ajouter_vehicule(Vehicule** tete, LigneCSV ligne) {
    Vehicule* courant = *tete;

    while (courant != NULL) {
        if (courant->vehicule_id == ligne.vehicule_id) {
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



int hauteur_AVL(Noeud_AVL* n) {
    return (n == NULL) ? 0 : n->hauteur;
}

int max_hauteur(int a, int b) {
    return (a > b) ? a : b;
}

int facteur_equilibre(Noeud_AVL* n) {
    if (n == NULL) return 0;
    return hauteur_AVL(n->fg) - hauteur_AVL(n->fd);
}

Noeud_AVL* creer_noeud_AVL(unsigned long long cle) {
    Noeud_AVL* n = malloc(sizeof(Noeud_AVL));

    if (n == NULL) {
        fprintf(stderr, "Erreur allocation AVL\n");
        exit(EXIT_FAILURE);
    }

    n->cle_accident = cle;
    n->vehicule = NULL;
    n->hauteur = 1;
    n->fg = NULL;
    n->fd = NULL;

    return n;
}

Noeud_AVL* rotation_droite(Noeud_AVL* y) {
    Noeud_AVL* x = y->fg;
    Noeud_AVL* t = x->fd;

    x->fd = y;
    y->fg = t;

    y->hauteur = 1 + max_hauteur(hauteur_AVL(y->fg), hauteur_AVL(y->fd));
    x->hauteur = 1 + max_hauteur(hauteur_AVL(x->fg), hauteur_AVL(x->fd));

    return x;
}

Noeud_AVL* rotation_gauche(Noeud_AVL* x) {
    Noeud_AVL* y = x->fd;
    Noeud_AVL* t = y->fg;

    y->fg = x;
    x->fd = t;

    x->hauteur = 1 + max_hauteur(hauteur_AVL(x->fg), hauteur_AVL(x->fd));
    y->hauteur = 1 + max_hauteur(hauteur_AVL(y->fg), hauteur_AVL(y->fd));

    return y;
}

Noeud_AVL* equilibrer(Noeud_AVL* n) {
    if (n == NULL) return NULL;

    int eq = facteur_equilibre(n);

    if (eq > 1) {
        if (facteur_equilibre(n->fg) < 0)
            n->fg = rotation_gauche(n->fg);
        return rotation_droite(n);
    }

    if (eq < -1) {
        if (facteur_equilibre(n->fd) > 0)
            n->fd = rotation_droite(n->fd);
        return rotation_gauche(n);
    }

    return n;
}



Noeud_AVL* insertion_AVL(Noeud_AVL* n, unsigned long long cle, LigneCSV ligne) {
    if (n == NULL) {
        n = creer_noeud_AVL(cle);
        n->vehicule = trouver_ajouter_vehicule(&n->vehicule, ligne);
        return n;
    }

    if (cle < n->cle_accident)
        n->fg = insertion_AVL(n->fg, cle, ligne);

    else if (cle > n->cle_accident)
        n->fd = insertion_AVL(n->fd, cle, ligne);

    else {
        trouver_ajouter_vehicule(&n->vehicule, ligne);
        return n;
    }

    n->hauteur = 1 + max_hauteur(hauteur_AVL(n->fg), hauteur_AVL(n->fd));

    return equilibrer(n);
}



Noeud_AVL* rechercher_accident(Noeud_AVL* n, unsigned long long cle) {
    if (n == NULL || n->cle_accident == cle)
        return n;

    if (cle < n->cle_accident)
        return rechercher_accident(n->fg, cle);

    return rechercher_accident(n->fd, cle);
}



Noeud_AVL* charger_crash_data(const char* chemin_csv) {
    FILE* fichier = fopen(chemin_csv, "r");

    if (fichier == NULL) {
        perror("Erreur ouverture CSV");
        return NULL;
    }

    Noeud_AVL* racine = NULL;
    LigneCSV ligne;
    int resultat;

    while ((resultat = lire_ligne_csv(fichier, &ligne)) != 0) {
        if (resultat == -1)
            continue;

        if (ligne.year < 2005 || ligne.year > 2024 ||
            ligne.collision_id < 0 || ligne.vehicule_id < 0)
            continue;

        unsigned long long cle =
            creer_cle_accident(ligne.year, ligne.collision_id);

        racine = insertion_AVL(racine, cle, ligne);
    }

    fclose(fichier);
    return racine;
}



void afficher_details_accidents(Noeud_AVL* n) {
    if (n == NULL) {
        printf("Accident introuvable.\n");
        return;
    }

    printf("\nAnnee : %u\n", (unsigned int)(n->cle_accident >> 32));
    printf("Identifiant : %u\n", (unsigned int)n->cle_accident);

    for (Vehicule* v = n->vehicule; v != NULL; v = v->suivant) {
        printf("\nVehicule : %d\n", v->vehicule_id);
        printf("Motif : %d\n", v->purpose);

        for (Victime* p = v->victime; p != NULL; p = p->suivant) {
            printf("  Usager : %d | Gravite : %d | Genre : %d\n",
                   p->user_type, p->severity, p->gender);
        }
    }
}



void liberer_AVL(Noeud_AVL* n) {
    if (n == NULL) return;

    liberer_AVL(n->fg);
    liberer_AVL(n->fd);
    liberer_vehicule(n->vehicule);
    free(n);
}

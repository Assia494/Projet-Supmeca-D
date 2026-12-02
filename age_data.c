
Chainon_age *creer_chainon_age(int age){
Chainon_age *nouveau = malloc(sizeof(Chainon_age));
	exit_if_null_pointer(nouveau);
	nouveau->age = age;
	for (int i = 0; i < 3; i++) {
    	 for (int j = 0; j < 5; j++) {
       	 	n->compteurs[i][j] = 0;
   		 }
    }
    n->suivant = NULL;
	nouveau->suivant = NULL;
	return nouveau;
}

void liberer_liste_ages (Chainon_age* tete){
    Chainon_age courant = tete;
	Chainon_age* suivant = NULL;

	while(courant != NULL){
        suivant = courant->suivant;
		free(courant);
		courant = suivant;
	}
}

Chainon_age* inserer_ou_maj_age(Chainon_age *tete, LigneCSV ligne) {
    int age = calculer_age(ligne.year, ligne.birth_year);
	Chainon_age **ptete = &tete;
	Chainon_age *courant = *ptete ;

    /* Donnee incoherente (annee de naissance apres l'accident, etc.) : on ignore */
    if (age < 0) {
        return tete;
    }

    /* Recherche de la position : on avance tant que l'age du chainon est plus petit */
    
    while (*ptete != NULL && (*ptete)->age < age) {
        ptete = &(*ptete)->suivant;
    }

    /* Age absent de la liste : on cree un chainon et on l'insere a cette position */
    if (*ptete == NULL || (*ptete)->age != age) {
        Chainon_age *nouveau = creer_chainon_age(age);
        nouveau->suivant = *ptete;
        *ptete = nouveau;
    }


    /* Mise a jour des compteurs (indices proteges contre les valeurs hors limites) */
        if ((ligne.gender == MASCULIN || ligne.gender == FEMININ) && (ligne.user_type >= CONDUCTEUR && ligne.user_type <= PIETON)) {
       		 courant->compteurs[ligne.gender][ligne.user_type]++ ;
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
        if (!verif_year(ligne.year, 2005, 2024)) {
            continue;
        }

        tete = inserer_ou_maj_age(tete, ligne);
    }

    fclose(fichier);
    return tete;
}


void afficher_pyramide_ages(Chainon_age *tete, int filtre_genre, int filtre_usager) {    //debut de la liste chaînée des âge, selectionne homme/femme/tlm, selectionne conducteur/pieteon/passager/tlm
    int afficher_hommes = (filtre_genre == 0 || filtre_genre == MASCULIN);           //Si le filtre est égal à 0 (donc tous les genres) OU s'il est égal à MASCULIN, alors afficher_hommes vaut 1
    int afficher_femmes = (filtre_genre == 0 || filtre_genre == FEMININ);  

    int nb_hommes, nb_femmes;                  // nb victimes masc/fem pour age du maillon en cours
    int total_victimes_retenues = 0;          // victimes fem + masc 
    int effectif_max = 0;                    //représente le plus grand effectif individuel parmi les deux côtés de la pyramide ( donc la maillon avec le plus d hommes ou de femmes ) 
    Chainon_age *maillon;                      // parcours la liste chaînée 

    if (tete == NULL) {
        printf("Aucune donnee a afficher car liste vide.\n");
        return;
    }

    // 1er passage : calcule total des victimes retenues et plus grand effectif (effectif_max)
    for (maillon = tete; maillon != NULL; maillon = maillon->suivant) {
        nb_hommes = 0;                 // on remet à 0 car on change de maillon donc d age (si on a calulcé pr les 18 ans et qu on passe a 19 on veut pas garder ceux de 18 dans nos compteurs pour 19ans)
        nb_femmes = 0;                //idem

        for (int type_usager = CONDUCTEUR; type_usager <= PIETON; type_usager++) {              //parcours diff. type usager car valeurs consecutives de conducteur a pieton (de 0 a 2)
            if (filtre_usager == 0 || filtre_usager == type_usager) {                          // si filtre_usager == 0 -> on veut tous les usagers sinon on conserve que le type usager correspondant 
                if (afficher_hommes) nb_hommes += maillon->compteurs[MASCULIN][type_usager];  // on additionne les compteurs des types d'usagers qui sont retenus par le filtre
                if (afficher_femmes) nb_femmes += maillon->compteurs[FEMININ][type_usager];
            }
        }

        total_victimes_retenues += nb_hommes + nb_femmes;             // servira à calculer les pourcentages dans la pyramide

        if (nb_hommes > effectif_max) effectif_max = nb_hommes;     //on compare nos effectif avec nos max actuels on remplace le max si effectif est plus grand 
        if (nb_femmes > effectif_max) effectif_max = nb_femmes;    //idem
    }

    if (total_victimes_retenues == 0) {                         // aucune victime ne correspond aux filtres séléctionnés
        printf("Aucune victime ne correspond a ces filtres.\n");  
        return;
    }

   //En tete : affiche info de séléction
   // printf("\n****************************** PYRAMIDE DES AGES *********************************\n"); moche
 
    printf("\n\033[1;36m");                          
    printf("=======================================\n");
    printf("          PYRAMIDE DES AGES\n");
    printf("=======================================\n");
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
    printf("%7s%-*s Age %-*s\n", "", LARGEUR_MAX_BARRE, "HOMMES", LARGEUR_MAX_BARRE, "FEMMES");    //%7s : affiche une chaîne sur une largeur de 7 caractères ; %-*s : affiche une chaîne sur une largeur définie par un argument, alignée à gauche ;LARGEUR_MAX_BARRE : donne la largeur utilisée pour les colonnes des barres.

    /* ---- 2e passage : une ligne par age ---- */                         // on fait 2 passages car on ne peut pas savoir dès le premier, lequel est le plus grand : 1er passage calcule les totaux et trouve la valeur maximale pour calibrer les barres et le 2e affiche réellement la pyramide 
    for (maillon = tete; maillon != NULL; maillon = maillon->suivant) {
        nb_hommes = 0;
        nb_femmes = 0;

        for (int type_usager = CONDUCTEUR; type_usager <= PIETON; type_usager++) {
            if (filtre_usager == 0 || filtre_usager == type_usager) {
                if (afficher_hommes) nb_hommes += maillon->compteurs[MASCULIN][type_usager];
                if (afficher_femmes) nb_femmes += maillon->compteurs[FEMININ][type_usager];
            }
        }

        if (nb_hommes == 0 && nb_femmes == 0) {
            continue;                              // sauter les âges sans victimes cad on abandnne le traitement du maillon présent pour passer au suivant
        }

        double pourcentage_hommes = 100.0 * nb_hommes / total_victimes_retenues;         // calcul pourcentages  pourcentages sont calculés par rapport au total général retenu, pas par rapport au total des hommes ou au total des femmes séparément
        double pourcentage_femmes = 100.0 * nb_femmes / total_victimes_retenues;

        int longueur_barre_hommes = nb_hommes * LARGEUR_MAX_BARRE / effectif_max;       // permet de calculer la longueur de la barre (le max a 30 # on calcule par proportionnalité)
        int longueur_barre_femmes = nb_femmes * LARGEUR_MAX_BARRE / effectif_max;

        if (nb_hommes > 0 && longueur_barre_hommes == 0) longueur_barre_hommes = 1;    //Si l'effectif est supérieur à zéro, mais que la longueur calculée est zéro, on lui donne une longueur de 1 
        if (nb_femmes > 0 && longueur_barre_femmes == 0) longueur_barre_femmes = 1;

        //afficher les hommes a gauche
        printf("%5.2f%% ", pourcentage_hommes);                                       // %.2f affiche 2 chiffres après la virgule, %% affiche le symbole % 
        printf("%*s", LARGEUR_MAX_BARRE - longueur_barre_hommes, "");                // sert à placer des espaces avant la barre, afin que la barre des hommes soit alignée vers le centre.
        for (int i = 0; i < longueur_barre_hommes; i++) {
            putchar('#');
        }

        //Age au centre 
        printf(" %3d ", maillon->age);    //%3d : réserve une largeur de 3 caractères pour l'entier pr de mieux aligner les âges

        // Côté femmes : barre, espaces de remplissage, puis pourcentage 
        for (int i = 0; i < longueur_barre_femmes; i++) {
            putchar('#');
        }
        printf("%*s", LARGEUR_MAX_BARRE - longueur_barre_femmes, "");
        printf(" %5.2f%%\n", pourcentage_femmes);      /* affiche un nombre à virgule flottante 
															(float ou double) avec 2 chiffres après la virgule, 
															sur une largeur minimale totale de 5 caractères 
															(espaces ajoutés à gauche si le nombre est plus court, point décimal compris).*/
    }

    printf("\n***************************************************************\n");
}

void menu_age_data(Chainon_age *tete){
	int choix_genre;
	int choix_usager;
	int continuer = 1;
	while(continuer){
		printf("\n\033[1;36m");
		printf("***************************************\n");
        printf("          MENU AGE_DATA\n");
        printf("***************************************\n");
		printf("\033[0m");
		printf("1. Consulter les statistiques par age\n");
        printf("0. Quitter\n");
		
        printf("\nVotre choix : ");
		
		if (scanf("%d", &continuer) != 1) { // Vérifie que l'utilisateur a bien saisi un entier
            printf("Saisie invalide.\n"); 
            while (getchar() != '\n'); //Vide le buffer jusqu'au retour à la ligne (supprime la saisie incorrecte)
            continuer = 1; 	//pour rester dans la boucle du menu
            continue;		//recommence le menu
        }
		if (continuer == 0) {
            printf("Retour au menu principal.\n");
            break;
        }
		if (continuer != 1) {
            printf("Choix invalide. Veuillez recommencer.\n");
            continuer = 1;
            continue;
        }
		printf("\n----------- FILTRE GENRE -----------\n");
        printf("0. Tous les genres\n");
        printf("%d. Hommes\n", MASCULIN);
        printf("%d. Femmes\n", FEMININ);

        printf("Votre choix : ");
		 if (scanf("%d", &choix_genre) != 1) {
            printf("Saisie invalide.\n");
            while (getchar() != '\n');
            continue;
        }

        if (choix_genre != 0 &&
            choix_genre != MASCULIN &&
            choix_genre != FEMININ) {

            printf("Choix invalide.\n");
            continue;
        }
		printf("\n--------- FILTRE TYPE USAGER ---------\n");
        printf("0. Tous les usagers\n");
        printf("%d. Conducteurs\n", CONDUCTEUR);
        printf("%d. Passagers\n", PASSAGER);
        printf("%d. Pietons\n", PIETON);

        printf("Votre choix : ");

        if (scanf("%d", &choix_usager) != 1) {
            printf("Saisie invalide.\n");
            while (getchar() != '\n');
            continue;
        }
		 if (choix_usager != 0 &&
            (choix_usager < CONDUCTEUR ||
             choix_usager > PIETON)) { //comme conducteur est le plus petit type d usager et pieton est le plus grand

            printf("Choix invalide.\n");
            continue;
        }
		 afficher_pyramide_ages(tete, choix_genre, choix_usager);
	}
}

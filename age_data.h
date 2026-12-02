    #ifndef AGE_DATA_H
      #define AGE_DATA_H

    #include "structures.h"
    #include "initialisation.h"
    #include "files.h"
    #include "utiles.h"

    Chainon_age* creer_chainon_age(int age);
    void liberer_liste_ages(Chainon_age* tete);
    Chainon_age* inserer_ou_maj_age(Chainon_age *tete, LigneCSV ligne);
    Chainon_age* charger_age_data(const char *chemin_csv);
    void afficher_pyramide_ages(Chainon_age *tete, int filtre_genre, int filtre_usager);
    void afficher_tranches_ages(Chainon_age *tete);
    void menu_age_data(Chainon_age *tete);

#endif

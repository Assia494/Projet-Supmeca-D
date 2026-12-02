    #ifndef INITILISATION_H
       #define INITILISATION_H

    #include "structures.h"

    void exit_if_null_pointer(void* pointer);
    int verif_year(int nb,int y1,int y2);
    int max_val_2(int a, int b);
    int min_val_2(int a, int b);
    int max_val_3(int a, int b, int c);
    int min_val_3(int a, int b, int c);
    int* cree_tab_year(int size);
    int* cree_tab_year(int size);
    int indiceAnnee (int year);
    void compter_accidents (pAccident a, int tab_stat[], int * acc);
    void compter_gravite(Victime* v, Statistiques* stats);

    #endif

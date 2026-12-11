#include "initialisation.h"

void exit_if_null_pointer(void* pointer) {                  // utile apres un malloc
    if (pointer == NULL) {
        fprintf(stderr, "Erreur : allocation memoire impossible.\n");
        exit(1);
    }
}

int verif_year(int nb, int y1, int y2) {
    return (y1 <= nb) && (nb <= y2);                         // 1 si verifie et 0 sinon
}

int max_val_2(int a, int b) {
    return (a > b) ? a : b;
}

int min_val_2(int a, int b) {
    return (a < b) ? a : b;
}

int max_val_3(int a, int b, int c) {
    return max_val_2(max_val_2(a, b), c);
}

int min_val_3(int a, int b, int c) {
    return min_val_2(min_val_2(a, b), c);
}

int indiceAnnee(int year) {
    return year - ANNEE_MIN;
}

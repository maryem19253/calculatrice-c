#include <stdio.h>
#include <string.h>
#include "historique.h"

void hist_init(Historique *h) {
    h->nb = 0;
}

void hist_ajouter(Historique *h, const char *ligne) {
    int index;
    if (h->nb < MAX_HISTORIQUE) {
        index = h->nb;
        h->nb++;
    } else {
        memmove(h->entrees[0], h->entrees[1],
                (MAX_HISTORIQUE - 1) * sizeof(h->entrees[0]));
        index = MAX_HISTORIQUE - 1;
    }
    snprintf(h->entrees[index], MAX_LIGNE, "%s", ligne);
}

void hist_afficher(const Historique *h) {
    printf("\n--- Historique (%d/%d) ---\n", h->nb, MAX_HISTORIQUE);
    if (h->nb == 0) {
        printf("Aucun calcul enregistre.\n");
        return;
    }
    for (int i = 0; i < h->nb; i++) {
        printf("%2d. %s\n", i + 1, h->entrees[i]);
    }
}

void hist_effacer(Historique *h) {
    h->nb = 0;
}

int hist_sauvegarder(const Historique *h, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "=== Historique Calculatrice ===\n");
    for (int i = 0; i < h->nb; i++) {
        fprintf(f, "%2d. %s\n", i + 1, h->entrees[i]);
    }
    fclose(f);
    return 1;
}
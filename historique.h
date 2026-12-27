#ifndef HISTORIQUE_H
#define HISTORIQUE_H

#define MAX_HISTORIQUE 20
#define MAX_LIGNE 128

typedef struct {
    char entrees[MAX_HISTORIQUE][MAX_LIGNE];
    int nb;
} Historique;

void hist_init(Historique *h);
void hist_ajouter(Historique *h, const char *ligne);
void hist_afficher(const Historique *h);
void hist_effacer(Historique *h);
int hist_sauvegarder(const Historique *h, const char *nom_fichier);

#endif
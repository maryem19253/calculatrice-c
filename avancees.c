#include "calculatrice.h"

double puissance(double base, int exp, int *erreur) {
    if (base == 0.0 && exp < 0) {
        *erreur = 1;
        return 0.0;
    }
    if (exp == 0) {
        *erreur = 0;
        return 1.0;
    }

    long long p = (exp < 0) ? -(long long)exp : (long long)exp;
    double resultat = 1.0;
    double facteur = base;

    while (p > 0) {
        if (p % 2 == 1) {
            resultat *= facteur;
        }
        p /= 2;
        if (p > 0) {
            facteur *= facteur;
        }
    }

    if (exp < 0) {
        resultat = 1.0 / resultat;
    }

    *erreur = 0;
    return (resultat == 0.0) ? 0.0 : resultat;
}

long long modulo(long long a, long long b, int *erreur) {
    if (b == 0) {
        *erreur = 1;
        return 0;
    }
    *erreur = 0;
    return a % b;
}

double racine_carree(double x, int *erreur) {
    if (x < 0.0) {
        *erreur = 1;
        return 0.0;
    }
    if (x == 0.0) {
        *erreur = 0;
        return 0.0;
    }

    double estimation = (x >= 1.0) ? x : 1.0;
    for (int i = 0; i < 100; i++) {
        double suivante = 0.5 * (estimation + x / estimation);
        double diff = suivante - estimation;
        if (diff < 0.0) {
            diff = -diff;
        }
        double echelle = (suivante > 1.0) ? suivante : 1.0;
        estimation = suivante;
        if (diff <= 1e-12 * echelle) {
            break;
        }
    }

    *erreur = 0;
    return estimation;
}

unsigned long long factorielle(int n, int *erreur) {
    if (n < 0 || n > 20) {
        *erreur = 1;
        return 0;
    }

    unsigned long long resultat = 1;
    for (int i = 2; i <= n; i++) {
        resultat *= (unsigned long long)i;
    }

    *erreur = 0;
    return resultat;
}
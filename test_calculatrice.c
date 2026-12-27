#include <stdio.h>
#include <assert.h>
#include "calculatrice.h"
#include "historique.h"

static int proche(double a, double b) {
    double diff = a - b;
    if (diff < 0.0) {
        diff = -diff;
    }
    return diff < 1e-9;
}

int main(void) {
    int err = 0;
    double r;
    long long m;
    unsigned long long f;

    assert(proche(addition(2.5, 3.5), 6.0));
    assert(proche(soustraction(10.0, 4.5), 5.5));
    assert(proche(multiplication(-3.0, 4.0), -12.0));

    r = division(10.0, 4.0, &err);
    assert(err == 0 && proche(r, 2.5));
    division(5.0, 0.0, &err);
    assert(err == 1);

    r = puissance(2.0, 10, &err);
    assert(err == 0 && proche(r, 1024.0));
    r = puissance(2.0, -3, &err);
    assert(err == 0 && proche(r, 0.125));
    r = puissance(0.0, 0, &err);
    assert(err == 0 && proche(r, 1.0));
    puissance(0.0, -2, &err);
    assert(err == 1);

    m = modulo(17, 5, &err);
    assert(err == 0 && m == 2);
    modulo(17, 0, &err);
    assert(err == 1);

    r = racine_carree(25.0, &err);
    assert(err == 0 && proche(r, 5.0));
    r = racine_carree(0.0, &err);
    assert(err == 0 && proche(r, 0.0));
    racine_carree(-9.0, &err);
    assert(err == 1);

    f = factorielle(0, &err);
    assert(err == 0 && f == 1ULL);
    f = factorielle(5, &err);
    assert(err == 0 && f == 120ULL);
    f = factorielle(20, &err);
    assert(err == 0 && f == 2432902008176640000ULL);
    factorielle(-1, &err);
    assert(err == 1);
    factorielle(21, &err);
    assert(err == 1);

    Historique h;
    hist_init(&h);
    assert(h.nb == 0);
    for (int i = 0; i < MAX_HISTORIQUE + 5; i++) {
        hist_ajouter(&h, "1 + 1 = 2");
    }
    assert(h.nb == MAX_HISTORIQUE);
    hist_effacer(&h);
    assert(h.nb == 0);

    printf("[OK] Tous les tests unitaires ont reussi !\n");
    return 0;
}
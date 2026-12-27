#include "calculatrice.h"

static double nettoyer_zero(double val) {
    return (val == 0.0) ? 0.0 : val;
}

double addition(double a, double b) {
    return nettoyer_zero(a + b);
}

double soustraction(double a, double b) {
    return nettoyer_zero(a - b);
}

double multiplication(double a, double b) {
    return nettoyer_zero(a * b);
}

double division(double a, double b, int *erreur) {
    if (b == 0.0) {
        *erreur = 1;
        return 0.0;
    }
    *erreur = 0;
    return nettoyer_zero(a / b);
}
#ifndef CALCULATRICE_H
#define CALCULATRICE_H

/* Operations de base */
double addition(double a, double b);
double soustraction(double a, double b);
double multiplication(double a, double b);
double division(double a, double b, int *erreur);

/* Operations avancees */
double puissance(double base, int exp, int *erreur);
long long modulo(long long a, long long b, int *erreur);
double racine_carree(double x, int *erreur);
unsigned long long factorielle(int n, int *erreur);

#endif
#include <stdio.h>
#include <string.h>
#include "calculatrice.h"
#include "historique.h"

static void vider_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

static int lire_ligne_propre(const char *message, char *buffer, size_t taille) {
    printf("%s", message);
    if (fgets(buffer, (int)taille, stdin) == NULL) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL) {
        vider_buffer();
    }
    return 1;
}

static int lire_entier(const char *message, int *valeur) {
    char ligne[128];
    char extra;
    if (!lire_ligne_propre(message, ligne, sizeof(ligne))) {
        return 0;
    }
    if (sscanf(ligne, " %d %c", valeur, &extra) != 1) {
        printf("Erreur : veuillez entrer un nombre entier valide.\n");
        return 0;
    }
    return 1;
}

static int lire_long(const char *message, long long *valeur) {
    char ligne[128];
    char extra;
    if (!lire_ligne_propre(message, ligne, sizeof(ligne))) {
        return 0;
    }
    if (sscanf(ligne, " %lld %c", valeur, &extra) != 1) {
        printf("Erreur : veuillez entrer un entier valide.\n");
        return 0;
    }
    return 1;
}

static int lire_double(const char *message, double *valeur) {
    char ligne[128];
    char extra;
    if (!lire_ligne_propre(message, ligne, sizeof(ligne))) {
        return 0;
    }
    if (sscanf(ligne, " %lf %c", valeur, &extra) != 1) {
        printf("Erreur : veuillez entrer un nombre valide.\n");
        return 0;
    }
    return 1;
}

static void afficher_menu(void) {
    printf("\n+------------------------------------+\n");
    printf("|      CALCULATRICE MODULAIRE C      |\n");
    printf("+------------------------------------+\n");
    printf("|  1. Addition        (a + b)        |\n");
    printf("|  2. Soustraction    (a - b)        |\n");
    printf("|  3. Multiplication  (a * b)        |\n");
    printf("|  4. Division        (a / b)        |\n");
    printf("|  5. Puissance       (a ^ n)        |\n");
    printf("|  6. Modulo          (a %% b)        |\n");
    printf("|  7. Racine carree   (sqrt(a))      |\n");
    printf("|  8. Factorielle     (n!)           |\n");
    printf("+------------------------------------+\n");
    printf("|  9. Afficher l'historique          |\n");
    printf("| 10. Exporter (historique.txt)      |\n");
    printf("| 11. Effacer l'historique           |\n");
    printf("|  0. Quitter                        |\n");
    printf("+------------------------------------+\n");
}

int main(void) {
    Historique hist;
    hist_init(&hist);

    int choix = -1;
    int erreur = 0;
    char trace[MAX_LIGNE];

    do {
        afficher_menu();
        if (!lire_entier("Votre choix : ", &choix)) {
            if (feof(stdin)) {
                break;
            }
            choix = -1;
            continue;
        }

        switch (choix) {
            case 1: {
                double a, b;
                if (lire_double("Premier nombre : ", &a) &&
                    lire_double("Deuxieme nombre : ", &b)) {
                    double res = addition(a, b);
                    snprintf(trace, sizeof(trace), "%.10g + %.10g = %.10g", a, b, res);
                    printf("Resultat : %s\n", trace);
                    hist_ajouter(&hist, trace);
                }
                break;
            }
            case 2: {
                double a, b;
                if (lire_double("Premier nombre : ", &a) &&
                    lire_double("Deuxieme nombre : ", &b)) {
                    double res = soustraction(a, b);
                    snprintf(trace, sizeof(trace), "%.10g - %.10g = %.10g", a, b, res);
                    printf("Resultat : %s\n", trace);
                    hist_ajouter(&hist, trace);
                }
                break;
            }
            case 3: {
                double a, b;
                if (lire_double("Premier nombre : ", &a) &&
                    lire_double("Deuxieme nombre : ", &b)) {
                    double res = multiplication(a, b);
                    snprintf(trace, sizeof(trace), "%.10g * %.10g = %.10g", a, b, res);
                    printf("Resultat : %s\n", trace);
                    hist_ajouter(&hist, trace);
                }
                break;
            }
            case 4: {
                double a, b;
                if (lire_double("Numerateur : ", &a) &&
                    lire_double("Denominateur : ", &b)) {
                    double res = division(a, b, &erreur);
                    if (erreur) {
                        printf("Erreur : division par zero impossible !\n");
                    } else {
                        snprintf(trace, sizeof(trace), "%.10g / %.10g = %.10g", a, b, res);
                        printf("Resultat : %s\n", trace);
                        hist_ajouter(&hist, trace);
                    }
                }
                break;
            }
            case 5: {
                double base;
                int exp;
                if (lire_double("Base : ", &base) &&
                    lire_entier("Exposant (entier) : ", &exp)) {
                    double res = puissance(base, exp, &erreur);
                    if (erreur) {
                        printf("Erreur : 0 eleve a une puissance negative est indefini.\n");
                    } else {
                        snprintf(trace, sizeof(trace), "%.10g ^ %d = %.10g", base, exp, res);
                        printf("Resultat : %s\n", trace);
                        hist_ajouter(&hist, trace);
                    }
                }
                break;
            }
            case 6: {
                long long a, b;
                if (lire_long("Premier entier : ", &a) &&
                    lire_long("Deuxieme entier : ", &b)) {
                    long long res = modulo(a, b, &erreur);
                    if (erreur) {
                        printf("Erreur : modulo par zero impossible !\n");
                    } else {
                        snprintf(trace, sizeof(trace), "%lld %% %lld = %lld", a, b, res);
                        printf("Resultat : %s\n", trace);
                        hist_ajouter(&hist, trace);
                    }
                }
                break;
            }
            case 7: {
                double x;
                if (lire_double("Nombre (>= 0) : ", &x)) {
                    double res = racine_carree(x, &erreur);
                    if (erreur) {
                        printf("Erreur : racine carree d'un nombre negatif impossible.\n");
                    } else {
                        snprintf(trace, sizeof(trace), "sqrt(%.10g) = %.10g", x, res);
                        printf("Resultat : %s\n", trace);
                        hist_ajouter(&hist, trace);
                    }
                }
                break;
            }
            case 8: {
                int n;
                if (lire_entier("Entier n (0 a 20) : ", &n)) {
                    unsigned long long res = factorielle(n, &erreur);
                    if (erreur) {
                        printf("Erreur : entrez un entier compris entre 0 et 20.\n");
                    } else {
                        snprintf(trace, sizeof(trace), "%d! = %llu", n, res);
                        printf("Resultat : %s\n", trace);
                        hist_ajouter(&hist, trace);
                    }
                }
                break;
            }
            case 9:
                hist_afficher(&hist);
                break;
            case 10:
                if (hist.nb == 0) {
                    printf("Historique vide : rien a exporter.\n");
                } else if (hist_sauvegarder(&hist, "historique.txt")) {
                    printf("Historique exporte dans 'historique.txt'.\n");
                } else {
                    printf("Erreur lors de l'ecriture du fichier.\n");
                }
                break;
            case 11:
                hist_effacer(&hist);
                printf("Historique efface.\n");
                break;
            case 0:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide (0 a 11).\n");
                break;
        }
    } while (choix != 0);

    return 0;
}
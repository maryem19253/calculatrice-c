# Calculatrice Modulaire en C

![Langage](https://img.shields.io/badge/Langage-C11-blue)
![Compilateur](https://img.shields.io/badge/Compilateur-GCC-green)
![Tests](https://img.shields.io/badge/Tests-Unitaires%20OK-brightgreen)

Mini-projet realise dans le cadre du TP **Git & GitHub**.
Calculatrice en ligne de commande structuree en plusieurs fichiers sources C, sans dependance externe (aucun `-lm` requis), avec gestion des erreurs, historique et tests unitaires.

## Fonctionnalites

- **Operations de base** : addition (`+`), soustraction (`-`), multiplication (`*`), division (`/`) avec gestion de la division par zero.
- **Operations avancees** : puissance (`a^n`), modulo (`a % b`), racine carree (Newton-Raphson), factorielle (`n!`, n de 0 a 20).
- **Historique** : 20 derniers calculs, affichage numerote, effacement et export vers `historique.txt`.
- **Saisie securisee** : lecture par ligne (`fgets` + `sscanf`).
- **Tests unitaires** : suite automatique (`test_calculatrice.c`).

## Architecture

| Fichier | Role |
| :--- | :--- |
| `calculatrice.h` | Declarations des operations |
| `operations.c` | `+`, `-`, `*`, `/` |
| `avancees.c` | `puissance`, `modulo`, `racine_carree`, `factorielle` |
| `historique.h` / `historique.c` | Historique et export fichier |
| `main.c` | Menu interactif |
| `test_calculatrice.c` | Tests unitaires (`assert`) |
| `Makefile` | Compilation, tests et nettoyage |
| `.gitignore` | Exclusion des binaires, `.o` et `historique.txt` |
| `.vscode/tasks.json` | Compilation rapide dans VS Code (`Ctrl+Shift+B`) |

## Compilation et tests

~~~bash
gcc -Wall -Wextra -std=c11 main.c operations.c avancees.c historique.c -o calculatrice
./calculatrice
~~~

Tests unitaires :

~~~bash
gcc -Wall -Wextra -std=c11 operations.c avancees.c historique.c test_calculatrice.c -o test_calculatrice
./test_calculatrice
~~~

## Auteur

- **Maryem Sahbeni** (GitHub : `@maryem19253`)
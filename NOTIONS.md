# Notions de C autorisées dans le projet

> Fichier tenu par l'enseignant. Le code fourni dans `logique/` et `tests/` n'utilise **que** les notions ci-dessous, et vos parties n'en ont pas besoin d'autres.
> Le moteur graphique (`moteur/`, `main.c`) n'est pas concerné : il peut utiliser tout ce qu'Allegro demande.

## ✅ Vues en cours

- Variables, types de base (`int`, `float`, `double`, `char`), constantes `#define`
- Casts explicites, division entière et modulo
- `printf`, `scanf` (peu utiles dans un jeu graphique, mais utiles pour déboguer)
- Conditions `if` / `else`, opérateur ternaire `? :`, `switch` / `case`
- Boucles `for`, `while`, `do … while`
- Fonctions et procédures, passage par valeur, **passage par adresse**
- Pointeurs vers une structure et l'opérateur `->` (vu rapidement)
- Tableaux automatiques 1D et **2D** (2D vu rapidement)
- Structures (`struct`, `typedef struct`)
- Chaînes de caractères (survolées) : tableaux de `char`, `'\0'` ; le projet les utilise pour les textes de l'affichage à l'écran (HUD)
- Programmation multi-fichiers : `.c` / `.h`, gardes d'inclusion `#ifndef`

## 🆕 Introduites par le projet

À expliquer dans un commentaire lors de leur première apparition.

| Notion | Bloc | Remarque |
|---|---|---|
| `rand()`, `srand()`, `RAND_MAX`, `time(NULL)` | A | `srand` uniquement dans `main.c` et dans les tests (graine fixe). |
| `math.h` : `sqrt`, `cos`, `sin`, `atan2`, `fabs`, `M_PI` | A à C (déjà dans le code de départ) | Angles en radians. Définir `M_PI` s'il manque. |
| `enum` | E | Pour les états (machine à états des missions, de la police). |
| `sprintf` / `snprintf` | E | Pour construire les textes du HUD. |
| `const` sur un paramètre pointeur | B | Pour dire « cette fonction ne modifie pas la carte ». |
| `short` | départ | Un entier plus petit : la carte de la ville compte des dizaines de milliers de cases. |

## ❌ Hors programme : ne pas utiliser dans `logique/` et `tests/`

- Allocation dynamique (`malloc`, `calloc`, `realloc`, `free`)
- Arithmétique des pointeurs, pointeurs de pointeurs, pointeurs de fonctions
- Listes chaînées et autres structures dynamiques
- Fichiers (`fopen`…) : le moteur peut en utiliser pour charger les assets
- Variables globales et `static` hors fonction
- Récursivité
- `goto`, macros avec paramètres, `union`, champs de bits
- Bibliothèques autres que la bibliothèque standard du C

*Exception : `tests/mini_test.h` est un fichier d'infrastructure fourni. Il utilise des macros et des variables `static`, et vous n'avez pas à le modifier. Vous devez en revanche savoir **lire** un test qui l'utilise.*

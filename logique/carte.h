/*
 * carte.h — La carte de la ville : une grille de NB_LIGNES x NB_COLONNES cases.
 *
 * Chaque case contient un code (CASE_ROUTE, CASE_BATIMENT...).
 * La case de la ligne l et de la colonne c se trouve dans carte.cases[l][c].
 * Elle occupe le carré de TAILLE_CASE pixels dont le coin haut-gauche
 * est le pixel (c * TAILLE_CASE, l * TAILLE_CASE) du monde.
 */
#ifndef CARTE_H
#define CARTE_H

#include "parametres.h"

/* ---------- Les types de case ---------- */
#define CASE_INCONNUE  (-1)   /* symbole non reconnu, ou case hors de la carte */
#define CASE_ROUTE       0    /* symbole '.' */
#define CASE_TROTTOIR    1    /* symbole ':' */
#define CASE_BATIMENT    2    /* symbole '#' */
#define CASE_HERBE       3    /* symbole ',' */
#define CASE_ARBRE       4    /* symbole 'T' (un palmier) */
#define CASE_EAU         5    /* symbole '~' */
#define CASE_PARKING     6    /* symbole 'P' */
#define CASE_CABINE      7    /* symbole 'C' : cabine téléphonique qui donne les missions (bloc E) */
#define CASE_GARAGE      8    /* symbole 'G' : garage de peinture qui efface les étoiles (bloc G) */
#define CASE_RECELEUR    9    /* symbole 'R' : garage du receleur, qui rachète les voitures (bloc E) */
#define CASE_PLACE      10    /* symbole '=' : une grande place (Bellecour, les Terreaux...), où l'on peut marcher */
#define CASE_RAIL       11    /* symbole '|' : voies ferrées des gares (infranchissables) */

typedef struct {
    /* short : un entier plus petit qu'un int (2 octets au lieu de 4). La carte compte 52 800 cases :
     * cela économise de la mémoire, et un short suffit largement pour stocker un type de case. */
    short cases[NB_LIGNES][NB_COLONNES];
} Carte;

/* Renvoie le type de case (CASE_...) correspondant à un symbole du plan, ou CASE_INCONNUE. */
int convertirSymbole(char symbole);

/* Remplit la carte à partir du plan de la ville écrit dans carte.c. */
void chargerCarte(Carte *pCarte);

/* Type de la case (ligne, colonne), ou CASE_INCONNUE si elle est hors de la carte. */
int typeDeCase(const Carte *pCarte, int ligne, int colonne);

/* 1 si la case (ligne, colonne) existe sur la carte, 0 sinon. */
int estSurLaCarte(int ligne, int colonne);

/* Bloc B — Partie 2 : type de la case qui contient le pixel (x, y) du monde. */
int typeDeCaseAuPixel(const Carte *pCarte, float x, float y);

/* ===== Bloc B — Partie 2 : les cases où l'on peut marcher ===== */

/* 1 si un personnage ou un véhicule peut se trouver sur ce type de case. */
int estPraticable(int typeCase);

/* Bloc B — Partie 3 : 1 si le carré de côté (2 * demiCote) centré en (x, y) ne touche que des cases praticables. */
int zoneLibre(const Carte *pCarte, float x, float y, float demiCote);

/* ===== Utilisé à partir du bloc C ===== */

/* Tire au hasard une case du type demandé. Renvoie 1 et remplit *pLigne, *pColonne si on en trouve une. */
int trouverCaseAuHasard(const Carte *pCarte, int typeCherche, int *pLigne, int *pColonne);

/* Tire au hasard une case dans le carré de rayon `rayon` cases autour de (ligneCentre, colonneCentre).
 * Attention : la case tirée peut être hors de la carte (typeDeCase renvoie alors CASE_INCONNUE). */
void caseAuHasardAutour(int ligneCentre, int colonneCentre, int rayon, int *pLigne, int *pColonne);

#endif

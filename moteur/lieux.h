/*
 * lieux.h — Les monuments et les quartiers de Lyon, pour l'affichage (moteur).
 */
#ifndef LIEUX_H
#define LIEUX_H

#define NB_MONUMENTS 18

typedef struct {
    const char *image;    /* nom de l'image : assets/images/monument-<image>.png */
    const char *nom;      /* nom affiché quand le héros passe à côté */
    int ligne, colonne;   /* case du coin haut-gauche */
    int hauteur, largeur; /* en cases */
} Monument;

typedef struct {
    const char *nom;
    int ligne0, ligne1, colonne0, colonne1;   /* rectangle de cases (bornes comprises) */
} Quartier;

/* Le monument numéro `numero` (de 0 à NB_MONUMENTS - 1), ou NULL. */
const Monument *monument(int numero);

/* Le nom du quartier qui contient la case (ligne, colonne). */
const char *nomDuQuartier(int ligne, int colonne);

#endif

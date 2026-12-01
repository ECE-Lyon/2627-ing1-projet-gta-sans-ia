/*
 * outils.h — ÉTAPE 1 (bloc A) : la boîte à outils.
 * Petites fonctions utilisées partout dans le jeu.
 */
#ifndef OUTILS_H
#define OUTILS_H

#include "parametres.h"

/* M_PI n'est pas toujours défini en C99 strict : on le définit nous-mêmes si besoin. */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct {
    float x, y;             /* coin haut-gauche, en pixels */
    float largeur, hauteur;
} Rectangle;

/* ----- Partie 1 ----- */
int borner(int valeur, int min, int max);
float bornerReel(float valeur, float min, float max);
int estDansIntervalle(int valeur, int min, int max);

/* ----- Partie 2 ----- */
int pixelVersCase(float pixel);      /* fonctionne aussi pour les pixels négatifs (case -1, -2...) */
float caseVersPixel(int numeroCase); /* pixel du bord gauche (ou haut) de la case */
float centreDeCase(int numeroCase);  /* pixel du centre de la case */

/* ----- Partie 3 ----- */
float distance(float x1, float y1, float x2, float y2);
int rectanglesSeChevauchent(Rectangle r1, Rectangle r2);

/* ----- Partie 4 ----- */
int hasardEntre(int a, int b);       /* entier au hasard entre a et b INCLUS */
int hasardPourcentage(int p);        /* 1 avec une probabilité de p %, 0 sinon */

/* ----- Ajoutés aux étapes 2 et 3 (angles) ----- */
float angleVers(float x1, float y1, float x2, float y2);   /* angle (radians) du vecteur (1) -> (2) */
float differenceAngles(float depart, float arrivee);       /* arrivee - depart, ramené entre -PI et PI */

#endif

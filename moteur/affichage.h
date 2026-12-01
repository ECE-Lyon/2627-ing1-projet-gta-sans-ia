#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "jeu.h"

/* Dessine toute la scène de la partie, SANS l'afficher à l'écran (utile pour faire des captures d'écran). */
void dessinerScene(Jeu *pJeu);

/* Dessine la partie en cours (ville, personnages, véhicules, HUD) et l'affiche à l'écran. */
void dessinerPartie(Jeu *pJeu);

/* Dessine l'écran de pause (la ville figée sous un voile sombre) et l'affiche à l'écran. */
void dessinerPause(Jeu *pJeu);

/* Dessine l'écran de fin de partie. rang : place dans les meilleurs scores (0 = premier), ou -1. */
void dessinerFinDePartie(Jeu *pJeu, int score, int rang);

/* Crée l'image de la mini-carte (3 pixels par case). À appeler une fois, après la création de la fenêtre. */
ALLEGRO_BITMAP *creerMiniCarte(void);

#endif

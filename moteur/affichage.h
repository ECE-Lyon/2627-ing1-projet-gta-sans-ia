#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "jeu.h"

/* Dessine la ville et l'affichage à l'écran (HUD) SANS les afficher à l'écran (utile aussi pour faire des captures d'écran). */
void dessinerScene(Jeu *pJeu);

/* Dessine la partie en cours (carte vue par la caméra, puis HUD) et l'affiche à l'écran. */
void dessinerPartie(Jeu *pJeu);

/* Dessine l'écran de pause (la ville figée, et le plan complet de Lyon) et l'affiche à l'écran. */
void dessinerPause(Jeu *pJeu);

/* Dessine l'écran de fin de partie. rang : place dans les meilleurs scores (0 = premier), ou -1. */
void dessinerFinDePartie(Jeu *pJeu, int score, int rang);

/* Même chose que dessinerPause, SANS l'afficher à l'écran (pour les captures d'écran). */
void dessinerEcranPause(Jeu *pJeu);

/* Crée le plan de la ville : une image d'un pixel par case (pour la mini-carte et l'écran de pause). */
ALLEGRO_BITMAP *creerPlan(void);
#endif

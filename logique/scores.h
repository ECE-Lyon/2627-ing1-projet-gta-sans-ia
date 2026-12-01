/*
 * scores.h — ÉTAPE 3 (bloc F) (partie 4) : le tableau des meilleurs scores.
 * Le tableau est rangé du meilleur au moins bon.
 */
#ifndef SCORES_H
#define SCORES_H

#include "parametres.h"

typedef struct {
    int scores[NB_MEILLEURS_SCORES];
    int nbScores;   /* nombre de cases utilisées (0 au départ) */
} TableauScores;

void initialiserTableauScores(TableauScores *pTableau);

/* Insère le score à sa place (en décalant les moins bons vers la fin).
 * Renvoie le rang obtenu (0 = meilleur score), ou -1 si le score n'entre pas dans le tableau. */
int insererScore(TableauScores *pTableau, int score);

#endif

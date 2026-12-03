#ifndef BOUCLE_DE_PARTIE_H
#define BOUCLE_DE_PARTIE_H

#include "jeu.h"

/* Crée une nouvelle partie (en remplaçant l'ancienne s'il y en avait une), puis la joue.
 * Renvoie true si la fenêtre a été fermée. */
bool nouvellePartie(Jeu *pJeu);

/* Boucle de jeu : lit le clavier, met à jour la logique, dessine. 60 fois par seconde.
 * Se termine avec Échap (retour au menu : renvoie false) ou si la fenêtre est fermée (renvoie true). */
bool jouerPartie(Jeu *pJeu);

#endif

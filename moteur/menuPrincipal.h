#ifndef MENU_PRINCIPAL_H
#define MENU_PRINCIPAL_H

#include "jeu.h"

/* Boucle du menu principal. Se termine quand le joueur quitte (Échap ou fermeture de la fenêtre). */
void menuPrincipal(Jeu *pJeu);

/* Réagit à une touche du menu. Renvoie true s'il faut quitter le jeu. */
bool toucheEnfonceeDansMenuPrincipal(Jeu *pJeu, int keycode);

void dessinerMenuPrincipal(Jeu *pJeu);

#endif

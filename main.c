/*
 * main.c — Point d'entrée de Vice Circuit.
 */
#include <stdlib.h>
#include <time.h>
#include <allegro5/allegro.h>   /* indispensable ici : sur Mac, Allegro a besoin de "prendre la main" sur main() */
#include "jeu.h"
#include "menuPrincipal.h"

int main(void) {
    Jeu jeu;

    srand((unsigned int) time(NULL));   /* graine du hasard : UNE SEULE FOIS, au lancement du programme */

    initialiserJeu(&jeu);
    menuPrincipal(&jeu);
    libererMemoireJeu(&jeu);
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include "boucleDePartie.h"
#include "affichage.h"

/* Met toutes les touches à "non appuyée". */
static void reinitialiserEntrees(Entrees *pEntrees) {
    pEntrees->haut = 0;
    pEntrees->bas = 0;
    pEntrees->gauche = 0;
    pEntrees->droite = 0;
    pEntrees->action = 0;
    pEntrees->tir = 0;
}

/* Traduit une touche Allegro (keycode) en champ de la structure Entrees.
 * enfoncee vaut 1 si la touche vient d'être enfoncée, 0 si elle vient d'être relâchée. */
static void changerEtatTouche(Entrees *pEntrees, int keycode, int enfoncee) {
    switch (keycode) {
        case ALLEGRO_KEY_UP:    pEntrees->haut = enfoncee;   break;
        case ALLEGRO_KEY_DOWN:  pEntrees->bas = enfoncee;    break;
        case ALLEGRO_KEY_LEFT:  pEntrees->gauche = enfoncee; break;
        case ALLEGRO_KEY_RIGHT: pEntrees->droite = enfoncee; break;
        case ALLEGRO_KEY_E:
            if (enfoncee) {
                pEntrees->action = 1;   /* remis à 0 après UNE mise à jour (voir jouerPartie) */
            }
            break;
        case ALLEGRO_KEY_F:
            if (enfoncee) {
                pEntrees->tir = 1;      /* pistolet à peinture : même principe que E */
            }
            break;
        default:
            break;
    }
}

/* Fin de partie : on enregistre le score, on affiche l'écran de fin, puis on attend la touche Entrée.
 * Renvoie true si la fenêtre a été fermée. */
static bool terminerPartie(Jeu *pJeu) {
    ALLEGRO_EVENT event;
    int score = pJeu->partie->argent;
    int rang = insererScore(&pJeu->scores, score);   /* étape 3 : le tableau des meilleurs scores */

    free(pJeu->partie);    /* la partie est finie : on ne pourra pas la reprendre */
    pJeu->partie = NULL;
    dessinerFinDePartie(pJeu, score, rang);
    while (true) {
        al_wait_for_event(pJeu->fifo, &event);
        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            return true;
        }
        if (event.type == ALLEGRO_EVENT_KEY_DOWN && (event.keyboard.keycode == ALLEGRO_KEY_ENTER
                                                     || event.keyboard.keycode == ALLEGRO_KEY_ESCAPE)) {
            return false;
        }
    }
}

bool nouvellePartie(Jeu *const pJeu) {
    free(pJeu->partie);   /* on oublie l'ancienne partie, s'il y en avait une */
    pJeu->partie = malloc(sizeof(Partie));
    if (pJeu->partie == NULL) {
        fprintf(stderr, "ERREUR : memoire insuffisante pour creer la partie.\n");
        exit(EXIT_FAILURE);
    }
    initialiserPartie(pJeu->partie);   /* VOTRE logique (logique/partie.c) */
    return jouerPartie(pJeu);
}

bool jouerPartie(Jeu *const pJeu) {
    ALLEGRO_EVENT event;

    reinitialiserEntrees(&pJeu->entrees);
    while (true) {
        al_wait_for_event(pJeu->fifo, &event);   /* attend le prochain événement */
        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                return true;

            case ALLEGRO_EVENT_KEY_DOWN:
                if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                    return false;                        /* retour au menu principal */
                }
                if (event.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                    if (mettreEnPause(pJeu)) {
                        return true;                     /* fenêtre fermée pendant la pause */
                    }
                    reinitialiserEntrees(&pJeu->entrees); /* des touches ont pu être relâchées pendant la pause */
                    break;
                }
                changerEtatTouche(&pJeu->entrees, event.keyboard.keycode, 1);
                break;

            case ALLEGRO_EVENT_KEY_UP:
                changerEtatTouche(&pJeu->entrees, event.keyboard.keycode, 0);
                break;

            case ALLEGRO_EVENT_TIMER:
                /* 1. La logique avance d'une image (VOTRE code, logique/partie.c). */
                mettreAJourPartie(pJeu->partie, &pJeu->entrees);
                pJeu->entrees.action = 0;   /* E et F ne doivent compter qu'une seule fois */
                pJeu->entrees.tir = 0;
                if (pJeu->partie->etat == PARTIE_TERMINEE && pJeu->partie->dureeMessage == 0) {
                    return terminerPartie(pJeu);   /* on laisse d'abord le message « Fin de partie » s'afficher */
                }

                /* 2. On ne dessine que si aucun autre événement n'attend : si l'ordinateur est lent,
                 *    on saute des affichages, mais la logique garde le bon rythme. */
                if (al_is_event_queue_empty(pJeu->fifo)) {
                    dessinerPartie(pJeu);
                }
                break;

            default:
                break;
        }
    }
}

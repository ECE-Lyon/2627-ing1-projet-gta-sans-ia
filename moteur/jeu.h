/*
 * jeu.h — L'application Allegro : fenêtre, file d'événements, minuteur, polices.
 *
 * À ne pas confondre avec Partie (logique/partie.h), qui contient les DONNÉES du jeu.
 * Jeu contient les outils d'Allegro, plus un pointeur vers la partie en cours.
 */
#ifndef JEU_H
#define JEU_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "partie.h"
#include "entrees.h"
#include "scores.h"
#include "sprites.h"

typedef struct {
    ALLEGRO_DISPLAY *fenetre;       /* la fenêtre du jeu */
    ALLEGRO_EVENT_QUEUE *fifo;      /* la file d'attente des événements (clavier, minuteur, fenêtre) */
    ALLEGRO_TIMER *timer;           /* le minuteur : un événement toutes les 1/IMAGES_PAR_SECONDE s */
    ALLEGRO_FONT *policeTitre;      /* très grande police (72 px) */
    ALLEGRO_FONT *policeMoyenne;    /* grande police (40 px) */
    ALLEGRO_FONT *policeTexte;      /* police de l'affichage à l'écran (HUD), 26 px */
    ALLEGRO_FONT *policePetite;     /* petite police (14 px) */
    Sprites sprites;                /* toutes les images du jeu (assets/images/) */
    ALLEGRO_BITMAP *miniCarte;      /* le plan de Lyon, un pixel par case (moteur/affichage.c) */
    Partie *partie;                 /* la partie en cours, ou NULL s'il n'y en a pas */
    Entrees entrees;                /* l'état du clavier pendant la partie */
    TableauScores scores;           /* meilleurs scores de la session */
} Jeu;

/* Initialise Allegro et ses modules, crée la fenêtre, charge les polices. Quitte en cas d'échec. */
void initialiserJeu(Jeu *pJeu);

/* Détruit tout ce qu'initialiserJeu a créé, ainsi que la partie en cours. */
void libererMemoireJeu(Jeu *pJeu);

/* Affiche l'écran de pause et attend la touche Espace.
 * Renvoie true si le joueur a fermé la fenêtre pendant la pause. */
bool mettreEnPause(Jeu *pJeu);

#endif

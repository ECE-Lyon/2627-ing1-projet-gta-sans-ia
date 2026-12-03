/*
 * sprites.h — Les images du jeu (dossier assets/images/, générées par generer_sprites.py).
 *
 * Véhicules et personnages sont dessinés tournés vers la droite (angle 0) : le moteur les fait tourner.
 * Les images « teinte » sont en niveaux de gris : le moteur les colore avec al_draw_tinted_...
 */
#ifndef SPRITES_H
#define SPRITES_H

#include <allegro5/allegro.h>
#include "lieux.h"

#define NB_TOITS             6
#define NB_IMAGES_MARCHE     4
#define NB_MODELES_SPRITES   4   /* berline, sport, camionnette, police : dans l'ordre des MODELE_... */

typedef struct {
    /* --- Le sol (cases de 64 x 64) --- */
    ALLEGRO_BITMAP *route, *trottoir, *herbe, *eau, *parking;
    ALLEGRO_BITMAP *tirets, *passage, *bordure, *ombreBord;     /* marquages, bordures de trottoir, ombres */
    ALLEGRO_BITMAP *place, *rail;                               /* sable rouge de Bellecour, voies ferrées */
    ALLEGRO_BITMAP *cabine, *garage, *receleur, *arbre;
    ALLEGRO_BITMAP *monuments[NB_MONUMENTS];                   /* dans l'ordre de moteur/lieux.c */
    ALLEGRO_BITMAP *toits[NB_TOITS];                           /* un toit couvre un bloc de 4 x 4 cases */
    /* --- Les véhicules --- */
    ALLEGRO_BITMAP *voitureTeinte[NB_MODELES_SPRITES];
    ALLEGRO_BITMAP *voitureDetails[NB_MODELES_SPRITES];
    ALLEGRO_BITMAP *voitureOmbre[NB_MODELES_SPRITES];
    ALLEGRO_BITMAP *gyrophare[2];                               /* deux états qui alternent */
    /* --- Les personnages --- */
    ALLEGRO_BITMAP *heros[NB_IMAGES_MARCHE];
    ALLEGRO_BITMAP *pietonTeinte[NB_IMAGES_MARCHE];
    ALLEGRO_BITMAP *pietonTete;
    ALLEGRO_BITMAP *ombrePersonnage;
    /* --- Les effets --- */
    ALLEGRO_BITMAP *etoile, *fumee, *tachePeinture, *boulePeinture;
} Sprites;

/* Charge toutes les images. Renvoie le nom du premier fichier introuvable, ou NULL si tout va bien. */
const char *chargerSprites(Sprites *pSprites);

/* Libère toutes les images. */
void libererSprites(Sprites *pSprites);

#endif

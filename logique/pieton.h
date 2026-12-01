/*
 * pieton.h — ÉTAPE 2 (bloc D) (partie 4) : les passants.
 * Les fonctions qui les font vivre (elles ont besoin de toute la partie) sont dans partie.h.
 */
#ifndef PIETON_H
#define PIETON_H

#define PIETON_FLANE     0   /* se promène sur le trottoir */
#define PIETON_FUIT      1   /* court pour s'éloigner du danger */
#define PIETON_ETOURDI   2   /* bousculé ou éclaboussé : voit des étoiles quelques secondes (personne n'est blessé) */

#define NB_COULEURS_PIETON  6
#define COULEUR_PEINTURE    NB_COULEURS_PIETON   /* couleur d'un passant repeint au pistolet à peinture */
#define DEMI_TAILLE_PIETON  9.0f                 /* demi-côté du carré qui sert aux collisions, en pixels */

typedef struct {
    int actif;
    float x, y;         /* centre, en pixels du monde */
    int direction;      /* VOIE_EST, VOIE_SUD... quand il flâne */
    float angleFuite;   /* direction de la fuite, en radians */
    int etat;           /* PIETON_... */
    int compteur;       /* images restantes avant de changer de direction ou d'état */
    int couleur;        /* de 0 à NB_COULEURS_PIETON (COULEUR_PEINTURE) */
} Pieton;

#endif

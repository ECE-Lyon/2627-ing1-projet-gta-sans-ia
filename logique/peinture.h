/*
 * peinture.h — ÉTAPE 4 (au choix) : le pistolet à peinture.
 * Une boule de peinture aveugle les poursuivants quelques secondes, ou repeint les passants et les voitures.
 * Personne n'est blessé. Les fonctions qui l'utilisent sont dans partie.h.
 */
#ifndef PEINTURE_H
#define PEINTURE_H

typedef struct {
    int actif;
    float x, y;     /* position, en pixels du monde */
    float vx, vy;   /* vitesse, en pixels par image */
    int duree;      /* images restantes avant que la boule retombe */
} Projectile;

#endif

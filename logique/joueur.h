/*
 * joueur.h — bloc B : le héros à pied.
 *
 * La caméra tourne avec le héros : il regarde toujours vers le haut de l'écran.
 * Les commandes sont donc « relatives » : ↑ avance, ↓ recule, ← et → font tourner.
 */
#ifndef JOUEUR_H
#define JOUEUR_H

#include "parametres.h"
#include "entrees.h"
#include "carte.h"

typedef struct {
    float x, y;             /* centre du héros, en pixels du monde */
    float angle;            /* direction du regard, en radians (0 = vers l'est, PI/2 = vers le sud) */
    int enMouvement;        /* 1 si le héros a bougé à cette image */
    int imageAnimation;     /* image de l'animation de marche : 0, 1, 2 ou 3 */
    int compteurAnimation;  /* compte les images pour savoir quand changer d'imageAnimation */
    int indiceVehicule;     /* indice du véhicule conduit dans partie.vehicules, ou -1 s'il est à pied */
} Joueur;

/* Place le héros, à pied, au centre de la case (ligne, colonne), tourné vers l'est. */
void initialiserJoueur(Joueur *pJoueur, int ligne, int colonne);

/* Partie 5 : ← et → font tourner le héros de ROTATION_PIETON radians par image. */
void tournerJoueur(Joueur *pJoueur, const Entrees *pEntrees);

/* Partie 1 : ↑ fait avancer dans la direction du regard, ↓ reculer (deux fois moins vite),
 * sans traverser le décor (on glisse le long des murs). Appelle tournerJoueur puis animerJoueur. */
void deplacerJoueurAPied(Joueur *pJoueur, const Entrees *pEntrees, const Carte *pCarte);

/* Partie 3 : déplace le héros de (dx, dy) pixels sans qu'il entre dans un mur : on essaie l'axe x, puis l'axe y,
 * séparément, pour qu'il glisse le long d'un mur pris en biais. Renvoie 1 s'il a bougé, 0 sinon. */
int avancerSansTraverserLesMurs(Joueur *pJoueur, float dx, float dy, const Carte *pCarte);

/* Partie 5 : fait avancer l'animation de marche si le héros a bougé, la remet au repos sinon. */
void animerJoueur(Joueur *pJoueur, int aBouge);

/* Partie 4 : la caméra se place sur la cible et son angle rattrape en douceur celui de la cible
 * (une part LISSAGE_CAMERA de l'écart à chaque image), pour que la ville ne tourne pas par à-coups. */
void mettreAJourCamera(float *pCameraX, float *pCameraY, float *pCameraAngle, float cibleX, float cibleY, float cibleAngle);

#endif

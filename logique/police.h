/*
 * police.h — ÉTAPE 3 (bloc F) : le niveau de recherche.
 * Les fonctions qui gèrent la police (elles ont besoin de toute la partie) sont dans partie.h.
 */
#ifndef POLICE_H
#define POLICE_H

typedef struct {
    int etoiles;                /* de 0 à ETOILES_MAX */
    int compteurBaisse;         /* images passées sans être vu par la police */
    int compteurArrestation;    /* images passées collé à une voiture de police */
    int compteurChocPolice;     /* délai avant qu'un nouveau choc avec la police compte */
} Recherche;

void initialiserRecherche(Recherche *pRecherche);

/* Partie 1 : ajoute des étoiles (sans dépasser ETOILES_MAX) et remet à zéro le compteur de baisse. */
void ajouterEtoiles(Recherche *pRecherche, int nombre);

/* Partie 1 : à appeler à chaque image. Si le héros n'est pas vu, le compteur avance ;
 * au bout de DUREE_BAISSE_ETOILE, une étoile disparaît. */
void faireBaisserEtoiles(Recherche *pRecherche, int estVuParLaPolice);

#endif

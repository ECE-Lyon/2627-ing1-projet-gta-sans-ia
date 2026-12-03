/*
 * trafic.h — bloc D : les voies de circulation et les feux.
 *
 * Les routes font 2 cases de large et on roule à droite :
 *   - route horizontale : la rangée du haut va vers l'OUEST, celle du bas vers l'EST ;
 *   - route verticale : la colonne de gauche va vers le SUD, celle de droite vers le NORD.
 * Là où deux routes se croisent (un carrefour), on peut aller dans toutes les directions.
 *
 * Les fonctions qui déplacent les voitures (elles ont besoin de toute la partie) sont dans partie.h.
 */
#ifndef TRAFIC_H
#define TRAFIC_H

#include "carte.h"

/* Les directions, dans l'ordre des aiguilles d'une montre : (direction + 1) % 4 tourne à droite. */
#define VOIE_AUCUNE     (-1)
#define VOIE_EST          0
#define VOIE_SUD          1
#define VOIE_OUEST        2
#define VOIE_NORD         3
#define VOIE_CARREFOUR    4

#define FEU_VERT    0
#define FEU_ORANGE  1
#define FEU_ROUGE   2

int estRoute(const Carte *pCarte, int ligne, int colonne);

/* Décalage en lignes / en colonnes quand on avance d'une case dans cette direction. */
int deltaLigne(int direction);
int deltaColonne(int direction);

/* Angle (radians) d'un véhicule qui roule dans cette direction. */
float angleDeDirection(int direction);

/* Partie 2 : sens de circulation de la case (VOIE_EST... VOIE_CARREFOUR), ou VOIE_AUCUNE si ce n'est pas une route. */
int voieDeLaCase(const Carte *pCarte, int ligne, int colonne);

/* Code fourni : 1 si, en partant de (ligne, colonne) tout droit dans cette direction,
 * on traverse le carrefour et on arrive sur une voie dans le bon sens. */
int sortieCorrecte(const Carte *pCarte, int ligne, int colonne, int direction);

/* Partie 2 : choisit au hasard la direction à prendre dans un carrefour (tout droit, à droite ou à gauche),
 * parmi celles qui mènent à une voie dans le bon sens. dejaTourne interdit un deuxième virage. */
int choisirDirectionTrafic(const Carte *pCarte, int ligne, int colonne, int direction, int dejaTourne);

/* Partie 3 : couleur du feu (FEU_VERT, FEU_ORANGE, FEU_ROUGE) pour les véhicules qui roulent
 * sur l'axe horizontal (axeHorizontal = 1) ou vertical (0), au temps nbImages. Tous les feux sont synchronisés. */
int couleurFeu(int nbImages, int axeHorizontal);

/* Partie 3 : 1 si une voiture qui roule dans cette direction et se trouve en (ligne, colonne) doit s'arrêter :
 * la case suivante est un carrefour (et la sienne n'en est pas un), et son feu n'est pas vert. 0 sinon. */
int doitSArreterAuFeu(const Carte *pCarte, int ligne, int colonne, int direction, int nbImages);

/* Partie 5 : la ville est grande. 1 si un objet en (x, y) est à plus de RAYON_VIE cases du héros
 * (en (herosX, herosY), en pixels) : il doit disparaître. 0 sinon. */
int tropLoinDuHeros(float x, float y, float herosX, float herosY);

#endif

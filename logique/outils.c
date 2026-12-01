/*
 * outils.c — ÉTAPE 1 (bloc A) : la boîte à outils.
 */
#include <stdlib.h>
#include <math.h>
#include "outils.h"

/* ===== Partie 1 ===== */

/* ===== TODO(etudiant) — Bloc A — Partie 1 : Bornes et intervalles ============================================
 * But       : borner ramène une valeur dans l'intervalle [min, max] (bornerReel : la même chose pour des float).
 *             estDansIntervalle dit si une valeur est dans [min, max], bornes comprises.
 * Reçoit    : valeur, min, max (min <= max). Rien n'est modifié.
 * Renvoie   : borner : la valeur bornée. estDansIntervalle : 1 (vrai) ou 0 (faux).
 * Exemples  : borner(15, 0, 10) -> 10 ; borner(-3, 0, 10) -> 0 ; borner(7, 0, 10) -> 7
 *             estDansIntervalle(10, 0, 10) -> 1 ; estDansIntervalle(11, 0, 10) -> 0
 * Pistes    : Combien de cas différents pour borner ? Que doit renvoyer estDansIntervalle quand valeur vaut max ?
 * Tests     : tests/test_outils.c -> testBornerValeurDansIntervalle, testBornerValeurTropGrande, testBornerValeurTropPetite, testEstDansIntervalleBornesIncluses
 * Indices   : docs/indices/bloc-A.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
int borner(int valeur, int min, int max) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) min;
    (void) max;
    return valeur;
}

/* TODO(etudiant) — Bloc A — Partie 1 (même spécification que borner) */
float bornerReel(float valeur, float min, float max) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) min;
    (void) max;
    return valeur;
}

/* TODO(etudiant) — Bloc A — Partie 1 (même spécification que borner) */
int estDansIntervalle(int valeur, int min, int max) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) valeur;
    (void) min;
    (void) max;
    return 0;
}

/* ===== Partie 2 ===== */

/* ===== TODO(etudiant) — Bloc A — Partie 2 : Pixels et cases ==================================================
 * But       : Passer d'une coordonnée en pixels (du monde) à un numéro de case, et inversement.
 *             Une case fait TAILLE_CASE = 64 pixels de côté.
 * Reçoit    : pixelVersCase : une coordonnée en pixels (x ou y, éventuellement négative).
 *             caseVersPixel, centreDeCase : un numéro de colonne ou de ligne.
 * Renvoie   : pixelVersCase : le numéro de la case qui contient ce pixel.
 *             caseVersPixel : le pixel du bord gauche (ou haut) de la case. centreDeCase : le pixel de son centre.
 * Exemples  : pixelVersCase(0) -> 0 ; pixelVersCase(63) -> 0 ; pixelVersCase(64) -> 1 ; pixelVersCase(-1) -> -1
 *             caseVersPixel(3) -> 192 ; centreDeCase(3) -> 224
 * Pistes    : Le pixel -1 est-il dans la case 0 ou dans la case -1 ? Que donne (int) (-1 / 64.0f) en C ?
 * Tests     : tests/test_outils.c -> testPixelVersCase, testPixelVersCaseNegatif, testCaseVersPixelEtCentre
 * Indices   : docs/indices/bloc-A.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
int pixelVersCase(float pixel) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pixel;
    return 0;
}

/* TODO(etudiant) — Bloc A — Partie 2 (même spécification que pixelVersCase) */
float caseVersPixel(int numeroCase) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) numeroCase;
    return 0;
}

/* TODO(etudiant) — Bloc A — Partie 2 (même spécification que pixelVersCase) */
float centreDeCase(int numeroCase) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) numeroCase;
    return 0;
}

/* ===== Partie 3 ===== */

/* ===== TODO(etudiant) — Bloc A — Partie 3 : Distances et rectangles ==========================================
 * But       : distance : la distance (en ligne droite) entre deux points.
 *             rectanglesSeChevauchent : 1 si deux rectangles ont une partie commune (se toucher par un bord ne compte pas).
 * Reçoit    : distance : (x1, y1) et (x2, y2) en pixels. rectanglesSeChevauchent : deux Rectangle (x, y du coin haut-gauche,
 *             largeur, hauteur, en pixels). Rien n'est modifié.
 * Renvoie   : distance : un float >= 0. rectanglesSeChevauchent : 1 ou 0.
 * Exemples  : distance(0, 0, 3, 4) -> 5
 *             {0, 0, 10, 10} et {5, 5, 10, 10} -> 1 ; {0, 0, 10, 10} et {10, 0, 5, 5} -> 0 (bord commun)
 * Pistes    : Quel théorème donne la longueur de l'hypoténuse ? Est-il plus simple de savoir quand deux rectangles
 *             se chevauchent, ou quand ils ne se chevauchent PAS ?
 * Tests     : tests/test_outils.c -> testDistance, testRectanglesSeChevauchent
 * Indices   : docs/indices/bloc-A.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
float distance(float x1, float y1, float x2, float y2) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) x1;
    (void) y1;
    (void) x2;
    (void) y2;
    return 0;
}

/* TODO(etudiant) — Bloc A — Partie 3 (même spécification que distance) */
int rectanglesSeChevauchent(Rectangle r1, Rectangle r2) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) r1;
    (void) r2;
    return 0;
}

/* ===== Partie 4 ===== */

/* ===== TODO(etudiant) — Bloc A — Partie 4 : Le hasard ========================================================
 * But       : hasardEntre : un entier tiré au hasard entre a et b, bornes comprises (accepte aussi b < a).
 *             hasardPourcentage : 1 avec une probabilité de p %, 0 sinon.
 * Reçoit    : hasardEntre : deux entiers a et b. hasardPourcentage : p entre 0 et 100.
 * Renvoie   : hasardEntre : un entier de [a, b]. hasardPourcentage : 1 ou 0.
 * Exemples  : hasardEntre(1, 6) -> 1, 2, 3, 4, 5 ou 6 ; hasardEntre(5, 5) -> 5 ; hasardEntre(6, 1) -> entre 1 et 6
 *             hasardPourcentage(0) -> toujours 0 ; hasardPourcentage(100) -> toujours 1
 * Pistes    : Entre quelles valeurs est rand() % n ? Combien de valeurs différentes y a-t-il entre a et b compris ?
 *             N'appelez PAS srand ici (c'est fait une seule fois, dans main.c).
 * Tests     : tests/test_outils.c -> testHasardEntreResteDansLesBornes, testHasardEntreCasParticuliers, testHasardPourcentage
 * Indices   : docs/indices/bloc-A.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
int hasardEntre(int a, int b) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) b;
    return a;
}

/* TODO(etudiant) — Bloc A — Partie 4 (même spécification que hasardEntre) */
int hasardPourcentage(int p) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) p;
    return 0;
}

/* ===== Angles ===== */

float angleVers(float x1, float y1, float x2, float y2) {
    /* atan2(dy, dx) donne l'angle du vecteur, entre -PI et PI.
     * L'axe y de l'écran va vers le BAS : un angle positif tourne dans le sens des aiguilles d'une montre. */
    return atan2f(y2 - y1, x2 - x1);
}

float differenceAngles(float depart, float arrivee) {
    /* fmodf(a, b) : le reste de la division de a par b (comme %, mais pour des float). On enlève les tours
     * complets, puis on ajoute ou retire un tour si besoin pour tomber entre -PI et PI. */
    float difference = fmodf(arrivee - depart, 2.0f * (float) M_PI);

    if (difference > M_PI) {
        difference -= 2.0f * (float) M_PI;
    } else if (difference < -M_PI) {
        difference += 2.0f * (float) M_PI;
    }
    return difference;
}

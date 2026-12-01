/*
 * joueur.c — ÉTAPE 1 (bloc B) : le héros à pied.
 */
#include <math.h>
#include "joueur.h"
#include "outils.h"

void initialiserJoueur(Joueur *pJoueur, int ligne, int colonne) {
    pJoueur->x = centreDeCase(colonne);
    pJoueur->y = centreDeCase(ligne);
    pJoueur->angle = 0;
    pJoueur->enMouvement = 0;
    pJoueur->imageAnimation = 0;
    pJoueur->compteurAnimation = 0;
    pJoueur->indiceVehicule = -1;
}

/* ===== Partie 4 : tourner ===== */

/* ===== TODO(etudiant) — Bloc B — Partie 4 : Tourner et s'animer ==============================================
 * But       : tournerJoueur : ← et → font tourner le héros de ROTATION_PIETON radians par image ; l'angle reste entre -PI et PI.
 *             animerJoueur : choisit l'image de marche (0 à 3). Immobile : image 0 (repos). En marche : on passe à
 *             l'image suivante toutes les IMAGES_PAR_PAS images, en boucle (0, 1, 2, 3, 0...).
 * Reçoit    : pJoueur (modifié : angle ; enMouvement, compteurAnimation, imageAnimation).
 *             pEntrees (gauche, droite). aBouge : 1 si le héros a bougé pendant cette image.
 * Renvoie   : rien.
 * Exemples  : droite appuyée : angle 0 -> ROTATION_PIETON ; gauche et droite ensemble : l'angle ne change pas
 *             angle presque PI + droite -> l'angle repasse du côté de -PI
 *             en marche, IMAGES_PAR_PAS appels -> image suivante ; arrêt -> image 0
 * Pistes    : Que vaut (droite - gauche) dans les 4 cas possibles ? Quel opérateur fait « boucler » un compteur ?
 * Tests     : tests/test_joueur.c -> testTourner, testAngleResteEntreMoinsPiEtPi, testAnimation
 * Indices   : docs/indices/bloc-B.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
void tournerJoueur(Joueur *pJoueur, const Entrees *pEntrees) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pJoueur;
    (void) pEntrees;
}

/* ===== Parties 1 et 2 : avancer, reculer, sans traverser le décor ===== */

/* ===== TODO(etudiant) — Bloc B — Partie 1 : Avancer et reculer ===============================================
 * But       : Faire tourner puis avancer (ou reculer) le héros à pied, d'une image, dans la direction où il regarde,
 *             sans entrer dans le décor. Au début : appeler tournerJoueur (partie 4). À la fin : appeler
 *             animerJoueur (partie 4) avec 1 si le héros a bougé, 0 sinon.
 * Reçoit    : pJoueur (modifié : x, y, angle, animation), pEntrees (touches appuyées : haut, bas...), pCarte.
 *             L'angle est en radians : 0 = vers l'est (la droite de la carte), PI/2 = vers le sud (l'axe y descend).
 * Renvoie   : rien.
 * Exemples  : angle 0, haut appuyé -> x augmente de VITESSE_PIETON, y ne change pas
 *             angle -PI/2 (nord), haut -> y diminue de VITESSE_PIETON ; bas -> recule de VITESSE_PIETON / 2
 *             mur juste devant -> le héros ne bouge pas sur cet axe (mais peut glisser sur l'autre)
 * Pistes    : Quelles sont les coordonnées (cos, sin) d'un point du cercle trigonométrique ?
 *             Pourquoi tester le déplacement en x puis en y séparément avec zoneLibre (demi-côté : TAILLE_HEROS / 2) ?
 * Tests     : tests/test_joueur.c -> testAvancerDansLaDirectionDuRegard, testReculerDeuxFoisMoinsVite, testAvancerEnDiagonale, testGlisseLeLongDuMur
 * Indices   : docs/indices/bloc-B.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
void deplacerJoueurAPied(Joueur *pJoueur, const Entrees *pEntrees, const Carte *pCarte) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pJoueur;
    (void) pEntrees;
    (void) pCarte;
}

/* ===== Partie 4 : l'animation ===== */

/* TODO(etudiant) — Bloc B — Partie 4 (même spécification que tournerJoueur) */
void animerJoueur(Joueur *pJoueur, int aBouge) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pJoueur;
    (void) aBouge;
}

/* ===== Partie 3 : la caméra ===== */

/* ===== TODO(etudiant) — Bloc B — Partie 3 : La caméra qui tourne =============================================
 * But       : Placer la caméra sur la cible (le héros ou sa voiture) et faire tourner son angle EN DOUCEUR vers celui de
 *             la cible : à chaque image, l'angle rattrape LISSAGE_CAMERA (12 %) de l'écart. L'angle de la caméra est la
 *             direction affichée vers le haut de l'écran : c'est ce qui fait tourner la ville.
 * Reçoit    : pCameraX, pCameraY, pCameraAngle : la caméra, MODIFIÉE (pixels, radians).
 *             cibleX, cibleY, cibleAngle : la position et l'angle de la cible.
 * Renvoie   : rien (les résultats sont écrits à travers les pointeurs).
 * Exemples  : caméra (0, 0, 0), cible (100, 50, 1.0) -> caméra (100, 50, 0.12)
 *             caméra d'angle 3.0, cible d'angle -3.0 : l'écart le plus court est d'environ +0.28 (on passe par PI),
 *               pas -6.0 : l'angle AUGMENTE un peu, puis est ramené entre -PI et PI
 * Pistes    : Que renvoie differenceAngles(3.0f, -3.0f) (outils.h) ? Pourquoi ne pas faire simplement cibleAngle - angle ?
 * Tests     : tests/test_joueur.c -> testCameraSurLaCible, testCameraTourneEnDouceur, testCameraPrendLePlusCourtChemin
 * Indices   : docs/indices/bloc-B.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
void mettreAJourCamera(float *pCameraX, float *pCameraY, float *pCameraAngle, float cibleX, float cibleY, float cibleAngle) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCameraX;
    (void) pCameraY;
    (void) pCameraAngle;
    (void) cibleX;
    (void) cibleY;
    (void) cibleAngle;
}

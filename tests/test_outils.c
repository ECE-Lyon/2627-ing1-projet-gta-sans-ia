/*
 * test_outils.c — bloc A : la boîte à outils.
 *
 * Bloc vérifié : A   (voir PROGRESSION.md)
 */
#include <stdlib.h>
#include "mini_test.h"
#include "outils.h"

/* Partie 1 */
void testBornerValeurDansIntervalle(void) { VERIFIER_EGAL_INT(borner(50, 0, 100), 50); }
void testBornerValeurTropGrande(void)     { VERIFIER_EGAL_INT(borner(150, 0, 100), 100); }
void testBornerValeurTropPetite(void)     { VERIFIER_EGAL_INT(borner(-3, 0, 100), 0); }

void testBornerReel(void) {
    VERIFIER_EGAL_FLOAT(bornerReel(2.5f, 0, 10), 2.5f, 0.0001);
    VERIFIER_EGAL_FLOAT(bornerReel(-0.5f, 0, 10), 0, 0.0001);
    VERIFIER_EGAL_FLOAT(bornerReel(10.25f, 0, 10), 10, 0.0001);
}

void testEstDansIntervalleBornesIncluses(void) {
    VERIFIER_EGAL_INT(estDansIntervalle(0, 0, 10), 1);
    VERIFIER_EGAL_INT(estDansIntervalle(10, 0, 10), 1);
    VERIFIER_EGAL_INT(estDansIntervalle(11, 0, 10), 0);
    VERIFIER_EGAL_INT(estDansIntervalle(-1, 0, 10), 0);
}

/* Partie 2 */
void testPixelVersCase(void) {
    VERIFIER_EGAL_INT(pixelVersCase(0), 0);
    VERIFIER_EGAL_INT(pixelVersCase(TAILLE_CASE - 1), 0);
    VERIFIER_EGAL_INT(pixelVersCase(TAILLE_CASE), 1);
}

void testPixelVersCaseNegatif(void) {   /* le piège : -1 pixel est dans la case -1, pas 0 */
    VERIFIER_EGAL_INT(pixelVersCase(-1), -1);
    VERIFIER_EGAL_INT(pixelVersCase(-TAILLE_CASE), -1);
    VERIFIER_EGAL_INT(pixelVersCase(-TAILLE_CASE - 1), -2);
}

void testCaseVersPixelEtCentre(void) {
    VERIFIER_EGAL_FLOAT(caseVersPixel(3), 3 * TAILLE_CASE, 0.001);
    VERIFIER_EGAL_FLOAT(centreDeCase(3), 3.5 * TAILLE_CASE, 0.001);
    VERIFIER_EGAL_INT(pixelVersCase(centreDeCase(7)), 7);
}

/* Partie 3 */
void testDistance(void) {
    VERIFIER_EGAL_FLOAT(distance(0, 0, 3, 4), 5, 0.001);
    VERIFIER_EGAL_FLOAT(distance(2, 2, 2, 2), 0, 0.001);
    VERIFIER_EGAL_FLOAT(distance(1, 1, -2, -3), 5, 0.001);
}

void testRectanglesSeChevauchent(void) {
    Rectangle a = { 0, 0, 10, 10 };
    Rectangle b = { 5, 5, 10, 10 };
    Rectangle c = { 10, 0, 10, 10 };   /* touche a par un bord seulement */
    Rectangle d = { 30, 30, 5, 5 };

    VERIFIER_EGAL_INT(rectanglesSeChevauchent(a, b), 1);
    VERIFIER_EGAL_INT(rectanglesSeChevauchent(a, c), 0);
    VERIFIER_EGAL_INT(rectanglesSeChevauchent(a, d), 0);
    VERIFIER_EGAL_INT(rectanglesSeChevauchent(b, a), 1);
}

void testRectangleDansUnAutre(void) {
    Rectangle grand = { 0, 0, 100, 100 };
    Rectangle petit = { 40, 40, 10, 10 };   /* entièrement à l'intérieur : aucun coin du grand n'est dans le petit */
    Rectangle croix = { 40, -20, 10, 200 }; /* le traverse de haut en bas */

    VERIFIER_EGAL_INT(rectanglesSeChevauchent(grand, petit), 1);
    VERIFIER_EGAL_INT(rectanglesSeChevauchent(petit, grand), 1);
    VERIFIER_EGAL_INT(rectanglesSeChevauchent(grand, croix), 1);
}

/* Partie 4 */
void testHasardEntreResteDansLesBornes(void) {
    int i, valeur;
    int vuMin = 0, vuMax = 0, horsBornes = 0;

    srand(42);   /* graine fixe : le test donne toujours le même résultat */
    for (i = 0; i < 10000; i++) {
        valeur = hasardEntre(3, 7);
        horsBornes += valeur < 3 || valeur > 7;
        vuMin += valeur == 3;
        vuMax += valeur == 7;
    }
    VERIFIER_EGAL_INT(horsBornes, 0);
    VERIFIER(vuMin > 0 && vuMax > 0, "les deux bornes doivent pouvoir sortir");
}

void testHasardEntreCasParticuliers(void) {
    int i, valeur;
    int horsBornes = 0;

    srand(42);
    VERIFIER_EGAL_INT(hasardEntre(5, 5), 5);
    for (i = 0; i < 1000; i++) {
        valeur = hasardEntre(9, 2);   /* bornes à l'envers */
        horsBornes += valeur < 2 || valeur > 9;
    }
    VERIFIER_EGAL_INT(horsBornes, 0);
}

void testHasardPourcentage(void) {
    int i;
    int jamais = 0, toujours = 0, trente = 0;

    srand(42);
    for (i = 0; i < 10000; i++) {
        jamais += hasardPourcentage(0);
        toujours += hasardPourcentage(100);
        trente += hasardPourcentage(30);
    }
    VERIFIER_EGAL_INT(jamais, 0);
    VERIFIER_EGAL_INT(toujours, 10000);
    VERIFIER(trente > 2700 && trente < 3300, "environ 30 % de vrais");
}

/* Partie 5 */
void testAngleVersLesQuatreDirections(void) {
    VERIFIER_EGAL_FLOAT(angleVers(0, 0, 10, 0), 0, 0.001);            /* vers la droite */
    VERIFIER_EGAL_FLOAT(angleVers(0, 0, 0, 10), M_PI / 2, 0.001);     /* vers le bas de l'écran (l'axe y descend) */
    VERIFIER_EGAL_FLOAT(fabsf(angleVers(5, 5, -5, 5)), M_PI, 0.001);  /* vers la gauche : PI ou -PI */
    VERIFIER_EGAL_FLOAT(angleVers(0, 0, 0, -10), -M_PI / 2, 0.001);   /* vers le haut */
}

void testDifferenceAnglesSimple(void) {
    VERIFIER_EGAL_FLOAT(differenceAngles(0, 1), 1, 0.001);
    VERIFIER_EGAL_FLOAT(differenceAngles(1, 0), -1, 0.001);
    VERIFIER_EGAL_FLOAT(differenceAngles(2, 2), 0, 0.001);
}

void testDifferenceAnglesCheminLePlusCourt(void) {
    VERIFIER_EGAL_FLOAT(differenceAngles(0, 3 * M_PI / 2), -M_PI / 2, 0.001);   /* 3/4 de tour à gauche = 1/4 à droite */
    VERIFIER_EGAL_FLOAT(differenceAngles(3, -3), 2 * M_PI - 6, 0.001);          /* on passe par PI, pas par 0 */
    VERIFIER_EGAL_FLOAT(differenceAngles(0, 10 * M_PI + 0.5f), 0.5f, 0.01);     /* plusieurs tours d'avance */
}

int main(void) {
    LANCER_TEST(testBornerValeurDansIntervalle);
    LANCER_TEST(testBornerValeurTropGrande);
    LANCER_TEST(testBornerValeurTropPetite);
    LANCER_TEST(testBornerReel);
    LANCER_TEST(testEstDansIntervalleBornesIncluses);
    LANCER_TEST(testPixelVersCase);
    LANCER_TEST(testPixelVersCaseNegatif);
    LANCER_TEST(testCaseVersPixelEtCentre);
    LANCER_TEST(testDistance);
    LANCER_TEST(testRectanglesSeChevauchent);
    LANCER_TEST(testRectangleDansUnAutre);
    LANCER_TEST(testHasardEntreResteDansLesBornes);
    LANCER_TEST(testHasardEntreCasParticuliers);
    LANCER_TEST(testHasardPourcentage);
    LANCER_TEST(testAngleVersLesQuatreDirections);
    LANCER_TEST(testDifferenceAnglesSimple);
    LANCER_TEST(testDifferenceAnglesCheminLePlusCourt);
    return BILAN_TESTS();
}

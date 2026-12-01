/*
 * test_scores.c — ÉTAPE 3 (bloc F) (partie 4) : le tableau des meilleurs scores.
 *
 * Bloc vérifié : F   (voir PROGRESSION.md)
 */
#include "mini_test.h"
#include "scores.h"

void testPremierScore(void) {
    TableauScores t;

    initialiserTableauScores(&t);
    VERIFIER_EGAL_INT(insererScore(&t, 300), 0);
    VERIFIER_EGAL_INT(t.nbScores, 1);
    VERIFIER_EGAL_INT(t.scores[0], 300);
}

void testRangementDecroissant(void) {
    TableauScores t;

    initialiserTableauScores(&t);
    insererScore(&t, 300);
    insererScore(&t, 900);
    VERIFIER_EGAL_INT(insererScore(&t, 500), 1);   /* s'insère au milieu */
    VERIFIER_EGAL_INT(t.scores[0], 900);
    VERIFIER_EGAL_INT(t.scores[1], 500);
    VERIFIER_EGAL_INT(t.scores[2], 300);
}

void testTableauPleinScoreTropFaible(void) {
    TableauScores t;
    int i;

    initialiserTableauScores(&t);
    for (i = 1; i <= NB_MEILLEURS_SCORES; i++) {
        insererScore(&t, i * 100);
    }
    VERIFIER_EGAL_INT(insererScore(&t, 50), -1);
    VERIFIER_EGAL_INT(t.nbScores, NB_MEILLEURS_SCORES);
    VERIFIER_EGAL_INT(t.scores[NB_MEILLEURS_SCORES - 1], 100);
}

void testTableauPleinLeDernierTombe(void) {
    TableauScores t;
    int i;

    initialiserTableauScores(&t);
    for (i = 1; i <= NB_MEILLEURS_SCORES; i++) {
        insererScore(&t, i * 100);   /* 500, 400, 300, 200, 100 */
    }
    VERIFIER_EGAL_INT(insererScore(&t, 1000), 0);
    VERIFIER_EGAL_INT(t.scores[0], 1000);
    VERIFIER_EGAL_INT(t.scores[NB_MEILLEURS_SCORES - 1], 200);   /* 100 est sorti du tableau */
}

void testScoreEgalPlaceApres(void) {
    TableauScores t;

    initialiserTableauScores(&t);
    insererScore(&t, 500);
    VERIFIER_EGAL_INT(insererScore(&t, 500), 1);   /* à égalité, le plus ancien reste devant */
}

int main(void) {
    LANCER_TEST(testPremierScore);
    LANCER_TEST(testRangementDecroissant);
    LANCER_TEST(testTableauPleinScoreTropFaible);
    LANCER_TEST(testTableauPleinLeDernierTombe);
    LANCER_TEST(testScoreEgalPlaceApres);
    return BILAN_TESTS();
}

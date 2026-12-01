/*
 * scores.c — ÉTAPE 3 (bloc F) (partie 4) : le tableau des meilleurs scores.
 */
#include "scores.h"

void initialiserTableauScores(TableauScores *pTableau) {
    pTableau->nbScores = 0;
}

/* ===== TODO(etudiant) — Bloc F — Partie 4 : Le tableau des records ===========================================
 * But       : Insérer un score dans le tableau des NB_MEILLEURS_SCORES (5) meilleurs, rangé du plus grand au plus petit.
 *             Le nouveau score se place AVANT le premier score strictement plus petit (à égalité, après les anciens) ;
 *             les suivants sont décalés d'une case ; si le tableau était plein, le dernier « tombe ».
 * Reçoit    : pTableau (modifié : scores[] et nbScores), le score.
 * Renvoie   : le rang obtenu (0 = meilleur), ou -1 si le score n'entre pas (tableau plein et score trop faible).
 * Exemples  : {} + 50 -> {50}, rang 0 ; {80, 50} + 60 -> {80, 60, 50}, rang 1
 *             {90, 80, 70, 60, 50} + 10 -> inchangé, -1 ; + 75 -> {90, 80, 75, 70, 60}, rang 2
 *             {80, 50} + 50 -> {80, 50, 50}, rang 2
 * Pistes    : Pour décaler, faut-il partir du début ou de la fin du tableau ? Essayez les deux sur papier.
 * Tests     : tests/test_scores.c -> testPremierScore, testRangementDecroissant, testTableauPleinScoreTropFaible, testTableauPleinLeDernierTombe, testScoreEgalPlaceApres
 * Indices   : docs/indices/bloc-F.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
int insererScore(TableauScores *pTableau, int score) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pTableau;
    (void) score;
    return -1;
}

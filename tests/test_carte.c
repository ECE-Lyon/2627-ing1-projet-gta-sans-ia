/*
 * test_carte.c — Tests de la carte (logique/carte.c).
 *
 * Exemple de fichier de test : chaque fonction test... vérifie UN comportement précis.
 * Ces tests passent dès le départ. Ils vous protègent si vous modifiez le plan de la ville.
 *
 * Bloc vérifié : toujours   (voir PROGRESSION.md)
 */
#include <stdlib.h>
#include "mini_test.h"
#include "carte.h"

void testConvertirSymboleConnu(void) {
    VERIFIER_EGAL_INT(convertirSymbole('.'), CASE_ROUTE);
    VERIFIER_EGAL_INT(convertirSymbole('#'), CASE_BATIMENT);
    VERIFIER_EGAL_INT(convertirSymbole('~'), CASE_EAU);
}

void testConvertirSymboleInconnu(void) {
    VERIFIER_EGAL_INT(convertirSymbole('?'), CASE_INCONNUE);
    VERIFIER_EGAL_INT(convertirSymbole(' '), CASE_INCONNUE);
}

/* Si quelqu'un fait une faute de frappe dans le plan, ce test le signale. */
void testToutesLesCasesSontConnues(void) {
    Carte carte;
    int ligne, colonne;

    chargerCarte(&carte);
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            if (carte.cases[ligne][colonne] == CASE_INCONNUE) {
                printf("    case inconnue en ligne %d, colonne %d\n", ligne, colonne);
            }
            VERIFIER(carte.cases[ligne][colonne] != CASE_INCONNUE, "le plan contient un symbole inconnu");
        }
    }
}

void testLesCoinsSontDesRoutes(void) {
    Carte carte;

    chargerCarte(&carte);
    VERIFIER_EGAL_INT(carte.cases[0][0], CASE_ROUTE);
    VERIFIER_EGAL_INT(carte.cases[0][NB_COLONNES - 1], CASE_ROUTE);
    VERIFIER_EGAL_INT(carte.cases[NB_LIGNES - 1][0], CASE_ROUTE);
    VERIFIER_EGAL_INT(carte.cases[NB_LIGNES - 1][NB_COLONNES - 1], CASE_ROUTE);
}

/* Les cases rares (2 garages sur 3100 cases) doivent toujours être trouvées, quelle que soit la graine. */
void testTrouverUneCaseRare(void) {
    Carte carte;
    int graine, ligne, colonne, trouvees = 0;

    chargerCarte(&carte);
    for (graine = 0; graine < 100; graine++) {
        srand(graine);
        trouvees += trouverCaseAuHasard(&carte, CASE_GARAGE, &ligne, &colonne) && carte.cases[ligne][colonne] == CASE_GARAGE;
    }
    VERIFIER_EGAL_INT(trouvees, 100);
    VERIFIER_EGAL_INT(trouverCaseAuHasard(&carte, CASE_INCONNUE, &ligne, &colonne), 0);
}

int main(void) {
    LANCER_TEST(testConvertirSymboleConnu);
    LANCER_TEST(testConvertirSymboleInconnu);
    LANCER_TEST(testToutesLesCasesSontConnues);
    LANCER_TEST(testLesCoinsSontDesRoutes);
    LANCER_TEST(testTrouverUneCaseRare);
    return BILAN_TESTS();
}

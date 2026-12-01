/*
 * mini_test.h — petit outil de tests automatiques (fichier d'infrastructure fourni).
 *
 * Vous n'avez pas à le modifier, ni à comprendre son fonctionnement interne
 * (il utilise des macros, hors programme). Vous devez en revanche savoir LIRE un test :
 *
 *     void testBornerTropGrand(void) {
 *         VERIFIER_EGAL_INT(borner(150, 0, 100), 100);   // on attend 100
 *     }
 *
 *     int main(void) {
 *         LANCER_TEST(testBornerTropGrand);
 *         return BILAN_TESTS();   // 0 si tout passe, 1 sinon
 *     }
 *
 * Vérifications disponibles :
 *     VERIFIER(condition, "message")                  la condition doit être vraie
 *     VERIFIER_EGAL_INT(obtenu, attendu)              deux entiers égaux
 *     VERIFIER_EGAL_FLOAT(obtenu, attendu, tolerance) deux réels égaux à la tolérance près
 */
#ifndef MINI_TEST_H
#define MINI_TEST_H

#include <stdio.h>
#include <math.h>

static int mt_tests_lances = 0;
static int mt_tests_echoues = 0;
static int mt_echec_courant = 0;

#define VERIFIER(condition, message) do {                                        \
        if (!(condition)) {                                                      \
            printf("    [ECHEC] %s:%d : %s\n", __FILE__, __LINE__, (message));   \
            mt_echec_courant = 1;                                                \
        }                                                                        \
    } while (0)

#define VERIFIER_EGAL_INT(obtenu, attendu) do {                                  \
        int mt_o = (int)(obtenu);                                                \
        int mt_a = (int)(attendu);                                               \
        if (mt_o != mt_a) {                                                      \
            printf("    [ECHEC] %s:%d : %s vaut %d, attendu %d\n",               \
                   __FILE__, __LINE__, #obtenu, mt_o, mt_a);                     \
            mt_echec_courant = 1;                                                \
        }                                                                        \
    } while (0)

#define VERIFIER_EGAL_FLOAT(obtenu, attendu, tolerance) do {                     \
        double mt_o = (double)(obtenu);                                          \
        double mt_a = (double)(attendu);                                         \
        if (fabs(mt_o - mt_a) > (tolerance)) {                                   \
            printf("    [ECHEC] %s:%d : %s vaut %g, attendu %g (a %g pres)\n",   \
                   __FILE__, __LINE__, #obtenu, mt_o, mt_a, (double)(tolerance)); \
            mt_echec_courant = 1;                                                \
        }                                                                        \
    } while (0)

#define LANCER_TEST(fonction) do {                                               \
        mt_echec_courant = 0;                                                    \
        mt_tests_lances++;                                                       \
        printf("  %s\n", #fonction);                                             \
        fonction();                                                              \
        if (mt_echec_courant) {                                                  \
            mt_tests_echoues++;                                                  \
            printf("  -> ECHEC\n");                                              \
        } else {                                                                 \
            printf("  -> ok\n");                                                 \
        }                                                                        \
    } while (0)

#define BILAN_TESTS()                                                            \
    (printf("\n  Bilan : %d test(s) reussi(s) sur %d\n",                         \
            mt_tests_lances - mt_tests_echoues, mt_tests_lances),                \
     (mt_tests_echoues == 0) ? 0 : 1)

#endif /* MINI_TEST_H */

/*
 * test_trafic.c — ÉTAPE 2 (bloc D) : la ville vivante.
 *
 * Bloc vérifié : D   (voir PROGRESSION.md)
 */
#include <stdlib.h>
#include <math.h>
#include "mini_test.h"
#include "partie.h"
#include "trafic.h"
#include "outils.h"

Entrees aucuneTouche(void) {
    Entrees e = { 0, 0, 0, 0, 0, 0 };
    return e;
}

/* Partie 2 : les voies */
void testSensDeCirculation(void) {
    Carte carte;

    chargerCarte(&carte);
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 0, 5), VOIE_OUEST);    /* rangée du haut d'une route horizontale */
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 1, 5), VOIE_EST);      /* rangée du bas */
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 5, 0), VOIE_SUD);      /* colonne de gauche d'une route verticale */
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 5, 1), VOIE_NORD);     /* colonne de droite */
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 12, 12), VOIE_CARREFOUR);
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 0, 0), VOIE_CARREFOUR); /* coin de la carte */
    VERIFIER_EGAL_INT(voieDeLaCase(&carte, 2, 5), VOIE_AUCUNE);    /* trottoir */
}

void testVirageAGaucheSeulementDepuisLaBonneCase(void) {
    Carte carte;

    chargerCarte(&carte);
    /* Venant de l'ouest sur la ligne 13, le carrefour occupe les colonnes 24 et 25. */
    VERIFIER_EGAL_INT(sortieCorrecte(&carte, 13, 24, VOIE_NORD), 0);   /* trop tôt : on prendrait la voie SUD à contresens */
    VERIFIER_EGAL_INT(sortieCorrecte(&carte, 13, 25, VOIE_NORD), 1);
    VERIFIER_EGAL_INT(sortieCorrecte(&carte, 13, 24, VOIE_SUD), 1);    /* virage à droite immédiat */
}

void testChoixTouJoursAutorise(void) {
    Carte carte;
    int i, direction;

    chargerCarte(&carte);
    srand(42);
    for (i = 0; i < 200; i++) {
        direction = choisirDirectionTrafic(&carte, 13, 24, VOIE_EST, 0);
        VERIFIER(direction == VOIE_EST || direction == VOIE_SUD, "depuis (13, 24) vers l'est : tout droit ou à droite");
    }
}

/* Partie 3 : les feux */
void testCycleDesFeux(void) {
    int image;
    int deuxVerts = 0;

    VERIFIER_EGAL_INT(couleurFeu(0, 1), FEU_VERT);
    VERIFIER_EGAL_INT(couleurFeu(5 * IMAGES_PAR_SECONDE, 1), FEU_ORANGE);
    VERIFIER_EGAL_INT(couleurFeu(6 * IMAGES_PAR_SECONDE, 1), FEU_ROUGE);
    VERIFIER_EGAL_INT(couleurFeu(0, 0), FEU_ROUGE);
    VERIFIER_EGAL_INT(couleurFeu(6 * IMAGES_PAR_SECONDE, 0), FEU_VERT);
    VERIFIER_EGAL_INT(couleurFeu(11 * IMAGES_PAR_SECONDE, 0), FEU_ORANGE);
    for (image = 0; image < 3 * DUREE_CYCLE_FEUX * IMAGES_PAR_SECONDE; image++) {
        deuxVerts += couleurFeu(image, 1) == FEU_VERT && couleurFeu(image, 0) == FEU_VERT;
    }
    VERIFIER_EGAL_INT(deuxVerts, 0);   /* jamais vert dans les deux sens en même temps */
}

/* Partie 1 : apparition */
void testApparitionSurUneVoie(void) {
    Partie partie;
    int i, indice, voie;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < 10; i++) {
        indice = apparitionVehiculeTrafic(&partie, 300);
        if (indice < 0) {
            continue;
        }
        voie = voieDeLaCase(&partie.carte, pixelVersCase(partie.vehicules[indice].y), pixelVersCase(partie.vehicules[indice].x));
        VERIFIER(voie >= VOIE_EST && voie <= VOIE_NORD, "une voiture apparaît sur une voie, pas dans un carrefour");
        VERIFIER_EGAL_INT(partie.vehicules[indice].direction, voie);
        VERIFIER(distance(partie.vehicules[indice].x, partie.vehicules[indice].y, partie.joueur.x, partie.joueur.y) >= 300,
                 "loin du héros");
    }
}

void testPasDeTraficSansPlace(void) {
    Partie partie;
    int i;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        partie.vehicules[i].actif = 1;     /* tableau plein */
    }
    VERIFIER_EGAL_INT(apparitionVehiculeTrafic(&partie, 0), -1);
}

void testModelesDuTraficAuHasard(void) {
    Partie partie;
    int i, indice, n;
    int compte[MODELE_POLICE + 1] = { 0 };   /* un compteur par modèle */

    srand(42);
    for (n = 0; n < 40; n++) {
        initialiserPartie(&partie);
        for (i = 0; i < NB_MAX_VEHICULES; i++) {
            partie.vehicules[i].actif = 0;
        }
        indice = apparitionVehiculeTrafic(&partie, 0);
        VERIFIER(indice >= 0, "il y a toujours de la place sur une carte vide");
        if (indice >= 0) {
            VERIFIER_EGAL_INT(partie.vehicules[indice].role, ROLE_TRAFIC);
            compte[partie.vehicules[indice].modele]++;
        }
    }
    VERIFIER(compte[MODELE_BERLINE] > compte[MODELE_SPORT], "plus de berlines que de voitures de sport");
    VERIFIER_EGAL_INT(compte[MODELE_POLICE], 0);   /* la police n'apparaît pas dans le trafic */
}

/* Simulation : pendant 1 minute de jeu, les voitures restent sur la route, dans le bon sens, et avancent. */
void testLeTraficRouleCorrectement(void) {
    Partie partie;
    Entrees e = aucuneTouche();
    float ancienX[NB_MAX_VEHICULES], ancienY[NB_MAX_VEHICULES];
    float parcours = 0;
    int image, i, horsRoute = 0, contresens = 0, voie;
    Vehicule *pV;

    srand(42);
    initialiserPartie(&partie);
    for (image = 0; image < 60 * IMAGES_PAR_SECONDE; image++) {
        for (i = 0; i < NB_MAX_VEHICULES; i++) {
            ancienX[i] = partie.vehicules[i].x;
            ancienY[i] = partie.vehicules[i].y;
        }
        mettreAJourPartie(&partie, &e);
        for (i = 0; i < NB_MAX_VEHICULES; i++) {
            pV = &partie.vehicules[i];
            if (!pV->actif || pV->role != ROLE_TRAFIC) {
                continue;
            }
            parcours += distance(ancienX[i], ancienY[i], pV->x, pV->y);
            if (typeDeCaseAuPixel(&partie.carte, pV->x, pV->y) != CASE_ROUTE) {
                horsRoute++;
            }
            voie = voieDeLaCase(&partie.carte, pixelVersCase(pV->y), pixelVersCase(pV->x));
            if (voie >= VOIE_EST && voie <= VOIE_NORD && pV->x == centreDeCase(pixelVersCase(pV->x))
                && pV->y == centreDeCase(pixelVersCase(pV->y)) && pV->direction != voie) {
                contresens++;
            }
        }
    }
    VERIFIER_EGAL_INT(horsRoute, 0);
    VERIFIER_EGAL_INT(contresens, 0);
    /* 14 voitures pendant 3600 images : au moins 0,5 pixel par image en moyenne chacune. */
    VERIFIER(parcours > 0.5f * NB_VOITURES_TRAFIC * 60 * IMAGES_PAR_SECONDE, "le trafic ne doit pas rester bloqué");
}

/* Partie 4 : les passants */
void testLesPassantsRestentSurLesTrottoirs(void) {
    Partie partie;
    Entrees e = aucuneTouche();
    int image, i, ailleurs = 0, type;

    srand(42);
    initialiserPartie(&partie);
    for (image = 0; image < 20 * IMAGES_PAR_SECONDE; image++) {
        mettreAJourPartie(&partie, &e);
        for (i = 0; i < NB_MAX_PIETONS; i++) {
            if (!partie.pietons[i].actif || partie.pietons[i].etat != PIETON_FLANE) {
                continue;
            }
            type = typeDeCaseAuPixel(&partie.carte, partie.pietons[i].x, partie.pietons[i].y);
            ailleurs += type != CASE_TROTTOIR && type != CASE_CABINE && type != CASE_GARAGE && type != CASE_RECELEUR;
        }
    }
    VERIFIER_EGAL_INT(ailleurs, 0);
}

void testUnPassantFuitLaVoitureDuHeros(void) {
    Partie partie;
    Vehicule *pV;

    srand(42);
    initialiserPartie(&partie);
    partie.joueur.indiceVehicule = 0;
    pV = &partie.vehicules[0];
    pV->role = ROLE_JOUEUR;
    pV->vitesse = 3.0f;
    partie.joueur.x = pV->x;
    partie.joueur.y = pV->y;
    partie.pietons[0].actif = 1;
    partie.pietons[0].etat = PIETON_FLANE;
    partie.pietons[0].x = pV->x + 100;
    partie.pietons[0].y = pV->y;
    mettreAJourPietons(&partie);
    VERIFIER_EGAL_INT(partie.pietons[0].etat, PIETON_FUIT);
}

void testFuiteContreUnMur(void) {
    Partie partie;
    Pieton *pP = &partie.pietons[0];
    int l, c;
    int trouve = 0;

    srand(42);
    initialiserPartie(&partie);
    /* Une case de trottoir dont la voisine de droite est un bâtiment */
    for (l = 1; l < NB_LIGNES - 1 && !trouve; l++) {
        for (c = 1; c < NB_COLONNES - 1 && !trouve; c++) {
            if (typeDeCase(&partie.carte, l, c) == CASE_TROTTOIR && typeDeCase(&partie.carte, l, c + 1) == CASE_BATIMENT) {
                trouve = 1;
                pP->actif = 1;
                pP->etat = PIETON_FUIT;
                pP->compteur = 10;
                pP->angleFuite = 0;                                   /* il fonce vers le mur, à l'est */
                pP->x = caseVersPixel(c + 1) - DEMI_TAILLE_PIETON - 1;  /* collé au mur */
                pP->y = centreDeCase(l);
            }
        }
    }
    VERIFIER(trouve, "la carte doit contenir un trottoir devant un bâtiment");
    fuirPieton(&partie.carte, pP);
    VERIFIER(pP->x < caseVersPixel(c), "le passant ne traverse pas le mur");
    VERIFIER(fabsf(pP->angleFuite) > 0.5f, "il change de direction");
    VERIFIER_EGAL_INT(pP->compteur, 9);
}

void testObstacleDevant(void) {
    Partie partie;
    Vehicule *pA = &partie.vehicules[0];
    Vehicule *pB = &partie.vehicules[1];
    int i;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        partie.vehicules[i].actif = 0;
    }
    partie.joueur.x = 0;                         /* le héros, à pied, très loin */
    partie.joueur.y = 0;
    initialiserVehicule(pA, MODELE_BERLINE, ROLE_TRAFIC, 1000, 1000, 0);   /* vers l'est */
    initialiserVehicule(pB, MODELE_BERLINE, ROLE_TRAFIC, 1080, 1000, 0);
    VERIFIER_EGAL_INT(obstacleDevant(&partie, 0), 1);   /* une voiture juste devant */
    VERIFIER_EGAL_INT(obstacleDevant(&partie, 1), 0);   /* pour B, A est derrière */
    pB->y = 1000 + TAILLE_CASE;
    VERIFIER_EGAL_INT(obstacleDevant(&partie, 0), 0);   /* sur l'autre voie : pas gênant */
    pB->actif = 0;
    partie.joueur.x = 1060;                      /* le héros traverse devant A */
    partie.joueur.y = 1000;
    VERIFIER_EGAL_INT(obstacleDevant(&partie, 0), 1);
    partie.joueur.indiceVehicule = 1;            /* ...sauf s'il est en voiture : on ne teste que les piétons */
    VERIFIER_EGAL_INT(obstacleDevant(&partie, 0), 0);
}

int main(void) {
    LANCER_TEST(testSensDeCirculation);
    LANCER_TEST(testVirageAGaucheSeulementDepuisLaBonneCase);
    LANCER_TEST(testChoixTouJoursAutorise);
    LANCER_TEST(testCycleDesFeux);
    LANCER_TEST(testApparitionSurUneVoie);
    LANCER_TEST(testPasDeTraficSansPlace);
    LANCER_TEST(testModelesDuTraficAuHasard);
    LANCER_TEST(testLeTraficRouleCorrectement);
    LANCER_TEST(testLesPassantsRestentSurLesTrottoirs);
    LANCER_TEST(testUnPassantFuitLaVoitureDuHeros);
    LANCER_TEST(testFuiteContreUnMur);
    LANCER_TEST(testObstacleDevant);
    return BILAN_TESTS();
}

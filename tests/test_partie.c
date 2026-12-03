/*
 * test_partie.c — Tests d'ensemble : on joue des parties entières avec des touches au hasard,
 * et on vérifie à chaque image que rien d'impossible ne se produit.
 *
 * Bloc vérifié : F   (voir PROGRESSION.md)
 */
#include <stdlib.h>
#include "mini_test.h"
#include "partie.h"
#include "outils.h"

Entrees touchesAuHasard(void) {
    Entrees e;

    e.haut = hasardPourcentage(55);
    e.bas = hasardPourcentage(15);
    e.gauche = hasardPourcentage(25);
    e.droite = hasardPourcentage(25);
    e.action = hasardPourcentage(3);
    e.tir = hasardPourcentage(5);
    return e;
}

void testPartiesAuHasard(void) {
    Partie partie;
    Entrees e = touchesAuHasard();
    int graine, image, i;
    int herosDansLeMur = 0, vehiculeHorsCarte = 0, incoherences = 0, nbVoitures = 0, nbMissions = 0;
    Vehicule *pV;

    for (graine = 1; graine <= 3; graine++) {
        srand(graine);
        initialiserPartie(&partie);
        for (image = 0; image < 5 * 60 * IMAGES_PAR_SECONDE && partie.etat != PARTIE_TERMINEE; image++) {
            if (image % 30 == 0) {
                e = touchesAuHasard();            /* on change de touches toutes les demi-secondes */
            }
            mettreAJourPartie(&partie, &e);
            e.action = 0;
            e.tir = 0;

            pV = vehiculeDuHeros(&partie);
            if (pV == NULL && !zoneLibre(&partie.carte, partie.joueur.x, partie.joueur.y, TAILLE_HEROS / 2.0f)) {
                herosDansLeMur++;
            }
            if (pV != NULL) {
                nbVoitures++;
                if (!pV->actif || pV->role != ROLE_JOUEUR) {
                    incoherences++;
                }
            }
            for (i = 0; i < NB_MAX_VEHICULES; i++) {
                pV = &partie.vehicules[i];
                if (pV->actif && !estPraticable(typeDeCaseAuPixel(&partie.carte, pV->x, pV->y))) {
                    vehiculeHorsCarte++;
                }
            }
            if (partie.argent < 0 || partie.recherche.etoiles < 0 || partie.recherche.etoiles > ETOILES_MAX
                || partie.chances < 0 || partie.multiplicateur < 1 || partie.multiplicateur > MULTIPLICATEUR_MAX) {
                incoherences++;
            }
            nbMissions += partie.mission.etat == MISSION_REUSSIE || partie.mission.etat == MISSION_ECHOUEE;
        }
    }
    VERIFIER_EGAL_INT(herosDansLeMur, 0);
    VERIFIER_EGAL_INT(vehiculeHorsCarte, 0);
    VERIFIER_EGAL_INT(incoherences, 0);
    VERIFIER(nbVoitures > 0, "au hasard, le héros a dû monter au moins une fois en voiture");
    printf("    (%d images passées en voiture, %d images de fin de mission)\n", nbVoitures, nbMissions);
}

/* Un scénario écrit à la main : prendre la voiture de sport garée à côté du départ, rouler, descendre. */
void testPrendreConduireDescendre(void) {
    Partie partie;
    Entrees e = { 0, 0, 0, 0, 0, 0 };
    int i;
    float x0;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < 40; i++) {                 /* avancer (le héros regarde vers l'est) jusqu'à la voiture */
        e.haut = 1;
        mettreAJourPartie(&partie, &e);
    }
    e.haut = 0;
    e.action = 1;
    mettreAJourPartie(&partie, &e);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, 0);
    VERIFIER_EGAL_INT(partie.vehicules[0].role, ROLE_JOUEUR);

    e.action = 0;
    e.haut = 1;                                /* accélérer */
    x0 = partie.vehicules[0].x;
    for (i = 0; i < 20; i++) {
        mettreAJourPartie(&partie, &e);
    }
    VERIFIER(partie.vehicules[0].x > x0, "la voiture avance");
    VERIFIER_EGAL_FLOAT(partie.joueur.x, partie.vehicules[0].x, 0.001);

    e.haut = 0;
    e.bas = 1;                                 /* freiner jusqu'à l'arrêt complet */
    for (i = 0; i < 25 && partie.vehicules[0].vitesse > 0.05f; i++) {
        mettreAJourPartie(&partie, &e);
    }
    e.bas = 0;
    e.action = 1;
    mettreAJourPartie(&partie, &e);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, -1);
    VERIFIER_EGAL_INT(partie.vehicules[0].role, ROLE_GAREE);
}

void testVolerUneVoitureDuTraficDonneUneEtoile(void) {
    Partie partie;
    Entrees e = { 0, 0, 0, 0, 1, 0 };
    int i, indice = -1;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (partie.vehicules[i].actif && partie.vehicules[i].role == ROLE_TRAFIC) {
            indice = i;
            break;
        }
    }
    partie.joueur.x = partie.vehicules[indice].x;   /* téléportation à côté de la voiture */
    partie.joueur.y = partie.vehicules[indice].y + 20;
    prendreOuQuitterVehicule(&partie);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, indice);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 1);
    (void) e;
}

int main(void) {
    LANCER_TEST(testPrendreConduireDescendre);
    LANCER_TEST(testVolerUneVoitureDuTraficDonneUneEtoile);
    LANCER_TEST(testPartiesAuHasard);
    return BILAN_TESTS();
}

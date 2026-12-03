/*
 * test_police.c — bloc F : recherché !
 *
 * Bloc vérifié : F   (voir PROGRESSION.md)
 */
#include <math.h>
#include <stdlib.h>
#include "mini_test.h"
#include "partie.h"
#include "outils.h"
#include "trafic.h"

/* Place une voiture de police juste à côté du héros (à 20 pixels). */
Vehicule * policeACote(Partie *pPartie) {
    Vehicule *pPolice = &pPartie->vehicules[NB_MAX_VEHICULES - 1];

    initialiserVehicule(pPolice, MODELE_POLICE, ROLE_POLICE, pPartie->joueur.x + 20, pPartie->joueur.y, 0);
    return pPolice;
}

/* Partie 1 */
void testEtoilesBornees(void) {
    Recherche r;

    initialiserRecherche(&r);
    ajouterEtoiles(&r, 3);
    ajouterEtoiles(&r, 4);
    VERIFIER_EGAL_INT(r.etoiles, ETOILES_MAX);
    ajouterEtoiles(&r, -10);
    VERIFIER_EGAL_INT(r.etoiles, 0);
}

void testLesEtoilesBaissentQuandOnNEstPasVu(void) {
    Recherche r;
    int i;

    initialiserRecherche(&r);
    ajouterEtoiles(&r, 2);
    for (i = 0; i < DUREE_BAISSE_ETOILE - 1; i++) {
        faireBaisserEtoiles(&r, 0);
    }
    VERIFIER_EGAL_INT(r.etoiles, 2);   /* pas encore */
    faireBaisserEtoiles(&r, 0);
    VERIFIER_EGAL_INT(r.etoiles, 1);
}

void testEtreVuRemetLeCompteurAZero(void) {
    Recherche r;
    int i;

    initialiserRecherche(&r);
    ajouterEtoiles(&r, 1);
    for (i = 0; i < DUREE_BAISSE_ETOILE - 1; i++) {
        faireBaisserEtoiles(&r, 0);
    }
    faireBaisserEtoiles(&r, 1);        /* repéré au dernier moment ! */
    faireBaisserEtoiles(&r, 0);
    VERIFIER_EGAL_INT(r.etoiles, 1);
}

void testHerosVuParLaPolice(void) {
    Partie partie;
    Vehicule *pPolice;
    int i;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        partie.vehicules[i].actif = 0;
    }
    VERIFIER_EGAL_INT(herosVuParLaPolice(&partie), 0);        /* pas de police */
    pPolice = policeACote(&partie);
    VERIFIER_EGAL_INT(herosVuParLaPolice(&partie), 1);
    pPolice->etourdi = 10;                                     /* pare-brise couvert de peinture */
    VERIFIER_EGAL_INT(herosVuParLaPolice(&partie), 0);
    pPolice->etourdi = 0;
    pPolice->x = partie.joueur.x + DISTANCE_VUE_POLICE + 1;   /* trop loin */
    VERIFIER_EGAL_INT(herosVuParLaPolice(&partie), 0);
    pPolice->role = ROLE_TRAFIC;                               /* un simple automobiliste ne compte pas */
    pPolice->x = partie.joueur.x + 20;
    VERIFIER_EGAL_INT(herosVuParLaPolice(&partie), 0);
}

/* Partie 2 */
void testLaPoliceApparaitLoin(void) {
    Partie partie;
    int indice;
    float d;

    srand(42);
    initialiserPartie(&partie);
    indice = apparitionPolice(&partie);
    VERIFIER(indice >= 0, "une voiture de police doit pouvoir apparaître");
    if (indice >= 0) {
        d = distance(partie.vehicules[indice].x, partie.vehicules[indice].y, partie.joueur.x, partie.joueur.y);
        VERIFIER(d >= 16 * TAILLE_CASE && d <= 30 * TAILLE_CASE, "ni trop près, ni trop loin");
        VERIFIER_EGAL_INT(partie.vehicules[indice].role, ROLE_POLICE);
    }
}

void testPasDePoliceSansPlace(void) {
    Partie partie;
    int i;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        partie.vehicules[i].actif = 1;           /* le tableau des véhicules est plein */
    }
    VERIFIER_EGAL_INT(apparitionPolice(&partie), -1);
}

void testLaPoliceDansLeSensDeLaVoie(void) {
    Partie partie;
    int i, indice, mauvaisSens = 0, nbApparues = 0;
    Vehicule *pV;

    srand(42);
    for (i = 0; i < 5; i++) {
        initialiserPartie(&partie);
        indice = apparitionPolice(&partie);
        if (indice >= 0) {
            nbApparues++;
            pV = &partie.vehicules[indice];
            mauvaisSens += fabsf(differenceAngles(pV->angle,
                angleDeDirection(voieDeLaCase(&partie.carte, pixelVersCase(pV->y), pixelVersCase(pV->x))))) > 0.01f;
        }
    }
    VERIFIER(nbApparues >= 3, "la police doit pouvoir apparaître");
    VERIFIER_EGAL_INT(mauvaisSens, 0);   /* on roule à droite, même dans la police */
}

/* Partie 3 : suivre la carte des distances */

/* Remplit la carte des distances vers le héros avec -1 partout (tout est inaccessible). */
void distancesInaccessibles(Partie *pPartie) {
    int l, c;

    for (l = 0; l < NB_LIGNES; l++) {
        for (c = 0; c < NB_COLONNES; c++) {
            pPartie->distancesHeros[l][c] = -1;
        }
    }
}

void testValeurDistance(void) {
    Partie partie;

    srand(42);
    initialiserPartie(&partie);
    distancesInaccessibles(&partie);
    partie.distancesHeros[50][60] = 7;
    partie.distancesRoute[50][60] = 2;
    VERIFIER_EGAL_INT(valeurDistance(&partie, 0, 50, 60), 7);
    VERIFIER_EGAL_INT(valeurDistance(&partie, 1, 50, 60), 2);
    VERIFIER_EGAL_INT(valeurDistance(&partie, 0, -1, 60), -1);            /* hors de la carte */
    VERIFIER_EGAL_INT(valeurDistance(&partie, 0, 50, NB_COLONNES), -1);
}

void testDescendreLesDistances(void) {
    Partie partie;
    int ligne = 50, colonne = 60;

    srand(42);
    initialiserPartie(&partie);
    distancesInaccessibles(&partie);
    /* Un petit chemin en L : (50,60)=4, (50,61)=3, (50,62)=2, (51,62)=1, (52,62)=0 (le héros). */
    partie.distancesHeros[50][60] = 4;
    partie.distancesHeros[50][61] = 3;
    partie.distancesHeros[50][62] = 2;
    partie.distancesHeros[51][62] = 1;
    partie.distancesHeros[52][62] = 0;
    descendreDistances(&partie, 0, 2, &ligne, &colonne);
    VERIFIER_EGAL_INT(ligne, 50);
    VERIFIER_EGAL_INT(colonne, 62);
    descendreDistances(&partie, 0, 10, &ligne, &colonne);   /* arrivé sur le héros, on n'en bouge plus */
    VERIFIER_EGAL_INT(ligne, 52);
    VERIFIER_EGAL_INT(colonne, 62);
}

void testDescendreSansPasserParLesMurs(void) {
    Partie partie;
    int ligne = 50, colonne = 60;

    srand(42);
    initialiserPartie(&partie);
    distancesInaccessibles(&partie);   /* -1 est plus petit que tout : il ne faut pas s'y laisser prendre ! */
    partie.distancesHeros[50][60] = 5;
    partie.distancesHeros[50][61] = 4;
    descendreDistances(&partie, 0, 1, &ligne, &colonne);
    VERIFIER_EGAL_INT(colonne, 61);
    VERIFIER_EGAL_INT(ligne, 50);
    descendreDistances(&partie, 0, 1, &ligne, &colonne);   /* plus de voisine meilleure : on reste */
    VERIFIER_EGAL_INT(colonne, 61);
    VERIFIER_EGAL_INT(ligne, 50);
}

void testLaPoliceSeRapproche(void) {
    Partie partie;
    Entrees e = { 0, 0, 0, 0, 0, 0 };
    int i, indice;
    float avant;

    srand(42);
    initialiserPartie(&partie);
    ajouterEtoiles(&partie.recherche, 1);
    indice = apparitionPolice(&partie);
    avant = distance(partie.vehicules[indice].x, partie.vehicules[indice].y, partie.joueur.x, partie.joueur.y);
    for (i = 0; i < 10 * IMAGES_PAR_SECONDE && partie.etat == PARTIE_EN_COURS; i++) {
        mettreAJourPartie(&partie, &e);
    }
    VERIFIER(partie.etat == PARTIE_ARRESTATION
             || distance(partie.vehicules[indice].x, partie.vehicules[indice].y, partie.joueur.x, partie.joueur.y) < avant / 2,
             "en 10 s, la police doit s'être nettement rapprochée (ou avoir arrêté le héros)");
}

/* Partie 4 */
void testArrestationAPied(void) {
    Partie partie;
    int i;

    srand(42);
    initialiserPartie(&partie);
    ajouterEtoiles(&partie.recherche, 2);
    policeACote(&partie);
    for (i = 0; i < DUREE_ARRESTATION; i++) {
        verifierArrestation(&partie);
    }
    VERIFIER_EGAL_INT(partie.etat, PARTIE_ARRESTATION);
}

void testPasDArrestationSiLaPoliceEstAveuglee(void) {
    Partie partie;
    int i;

    srand(42);
    initialiserPartie(&partie);
    ajouterEtoiles(&partie.recherche, 2);
    policeACote(&partie)->etourdi = DUREE_ETOURDI;
    for (i = 0; i < 2 * DUREE_ARRESTATION; i++) {
        verifierArrestation(&partie);
    }
    VERIFIER_EGAL_INT(partie.etat, PARTIE_EN_COURS);
}

void testSanctionDeLArrestation(void) {
    Partie partie;
    Vehicule *pPolice;

    srand(42);
    initialiserPartie(&partie);
    partie.argent = 1000;
    ajouterEtoiles(&partie.recherche, 3);
    pPolice = policeACote(&partie);
    partie.joueur.x += 200;   /* le héros s'était éloigné : il est ramené au point de départ */
    appliquerArrestation(&partie);
    VERIFIER_EGAL_INT(partie.chances, CHANCES_DEPART - 1);
    VERIFIER_EGAL_INT(partie.argent, 500);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 0);
    VERIFIER_EGAL_INT(pPolice->actif, 0);
    VERIFIER_EGAL_FLOAT(partie.joueur.x, centreDeCase(COLONNE_DEPART), 0.001);
    VERIFIER_EGAL_INT(partie.etat, PARTIE_EN_COURS);
}

void testFinDePartieSansChance(void) {
    Partie partie;

    srand(42);
    initialiserPartie(&partie);
    partie.chances = 1;
    appliquerArrestation(&partie);
    VERIFIER_EGAL_INT(partie.etat, PARTIE_TERMINEE);
}

int main(void) {
    LANCER_TEST(testEtoilesBornees);
    LANCER_TEST(testLesEtoilesBaissentQuandOnNEstPasVu);
    LANCER_TEST(testEtreVuRemetLeCompteurAZero);
    LANCER_TEST(testHerosVuParLaPolice);
    LANCER_TEST(testLaPoliceApparaitLoin);
    LANCER_TEST(testPasDePoliceSansPlace);
    LANCER_TEST(testLaPoliceDansLeSensDeLaVoie);
    LANCER_TEST(testValeurDistance);
    LANCER_TEST(testDescendreLesDistances);
    LANCER_TEST(testDescendreSansPasserParLesMurs);
    LANCER_TEST(testLaPoliceSeRapproche);
    LANCER_TEST(testArrestationAPied);
    LANCER_TEST(testPasDArrestationSiLaPoliceEstAveuglee);
    LANCER_TEST(testSanctionDeLArrestation);
    LANCER_TEST(testFinDePartieSansChance);
    return BILAN_TESTS();
}

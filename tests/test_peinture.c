/*
 * test_peinture.c — bloc G : le pistolet à peinture et le garage de peinture.
 *
 * Bloc vérifié : G   (voir PROGRESSION.md)
 */
#include <stdlib.h>
#include "mini_test.h"
#include "partie.h"
#include "outils.h"

/* Une partie calme : ni véhicules, ni passants, ni boules. Le héros est à pied sur le trottoir, tourné vers l'est. */
void partieCalme(Partie *pPartie) {
    int i;

    srand(42);
    initialiserPartie(pPartie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        pPartie->vehicules[i].actif = 0;
    }
    for (i = 0; i < NB_MAX_PIETONS; i++) {
        pPartie->pietons[i].actif = 0;
    }
    for (i = 0; i < NB_MAX_PROJECTILES; i++) {
        pPartie->projectiles[i].actif = 0;
    }
    pPartie->joueur.indiceVehicule = -1;
    pPartie->joueur.angle = 0;
}

/* Partie 1 */
void testTirDevantLeHeros(void) {
    Partie partie;
    Projectile *pB = &partie.projectiles[0];

    partieCalme(&partie);
    tirerPeinture(&partie);
    VERIFIER(pB->actif, "la boule doit être active");
    VERIFIER(pB->x > partie.joueur.x, "la boule doit partir devant le héros");                       /* devant lui (il regarde vers l'est) */
    VERIFIER_EGAL_FLOAT(pB->y, partie.joueur.y, 0.01f);
    VERIFIER_EGAL_FLOAT(pB->vx, VITESSE_PROJECTILE, 0.01f);
    VERIFIER_EGAL_FLOAT(pB->vy, 0, 0.01f);
    VERIFIER_EGAL_INT(pB->duree, DUREE_PROJECTILE);
    VERIFIER_EGAL_INT(partie.compteurTir, CADENCE_TIR);
}

void testTirDansUneCaseLibre(void) {
    Partie partie;

    partieCalme(&partie);
    partie.projectiles[0].actif = 1;
    partie.projectiles[0].x = 12345;
    tirerPeinture(&partie);
    VERIFIER_EGAL_FLOAT(partie.projectiles[0].x, 12345, 0.01f);   /* la boule déjà en vol n'est pas écrasée */
    VERIFIER(partie.projectiles[1].actif, "la boule doit aller dans la première case libre");
}

void testTirTableauPlein(void) {
    Partie partie;
    int i;

    partieCalme(&partie);
    for (i = 0; i < NB_MAX_PROJECTILES; i++) {
        partie.projectiles[i].actif = 1;
        partie.projectiles[i].duree = 7;
    }
    tirerPeinture(&partie);   /* aucune place : rien ne change, et surtout pas de débordement */
    for (i = 0; i < NB_MAX_PROJECTILES; i++) {
        VERIFIER_EGAL_INT(partie.projectiles[i].duree, 7);
    }
}

void testTirDepuisUneVoitureQuiRoule(void) {
    Partie partie;
    Vehicule *pV;

    partieCalme(&partie);
    pV = &partie.vehicules[0];
    initialiserVehicule(pV, MODELE_BERLINE, ROLE_JOUEUR, partie.joueur.x, partie.joueur.y, 0);
    pV->vitesse = 5;
    partie.joueur.indiceVehicule = 0;
    tirerPeinture(&partie);
    VERIFIER(partie.projectiles[0].actif, "la boule doit être active");
    VERIFIER(partie.projectiles[0].vx > VITESSE_PROJECTILE, "la vitesse de la voiture s'ajoute à celle de la boule");   /* la boule part plus vite que la voiture */
    VERIFIER(distanceAuVehicule(pV, partie.projectiles[0].x, partie.projectiles[0].y) > 0, "la boule doit partir devant le capot");   /* devant le capot */
}

/* Partie 2 */
void testLaBouleAvance(void) {
    Partie partie;
    Projectile b = { 1, 0, 0, 3, -2, 10 };

    partieCalme(&partie);
    b.x = partie.joueur.x;
    b.y = partie.joueur.y;
    deplacerProjectile(&b, &partie.carte);
    VERIFIER(b.actif, "la boule doit rester active");
    VERIFIER_EGAL_FLOAT(b.x, partie.joueur.x + 3, 0.01f);
    VERIFIER_EGAL_FLOAT(b.y, partie.joueur.y - 2, 0.01f);
    VERIFIER_EGAL_INT(b.duree, 9);
}

void testLaBouleRetombe(void) {
    Partie partie;
    Projectile b = { 1, 0, 0, 1, 0, 1 };

    partieCalme(&partie);
    b.x = partie.joueur.x;
    b.y = partie.joueur.y;
    deplacerProjectile(&b, &partie.carte);
    VERIFIER(!b.actif, "la boule doit disparaître");
}

void testLaBouleSEcraseSurUnMur(void) {
    Partie partie;
    Projectile b = { 1, 0, 0, 0, 0, 30 };
    int ligne, colonne;

    partieCalme(&partie);
    trouverCaseAuHasard(&partie.carte, CASE_BATIMENT, &ligne, &colonne);
    b.x = centreDeCase(colonne) - TAILLE_CASE / 2.0f - 4;   /* juste à gauche du bâtiment... */
    b.y = centreDeCase(ligne);
    b.vx = 10;                                             /* ...et elle fonce dedans */
    deplacerProjectile(&b, &partie.carte);
    VERIFIER(!b.actif, "la boule doit disparaître");
}

void testUneBouleInactiveNeBougePas(void) {
    Partie partie;
    Projectile b = { 0, 100, 100, 5, 5, 10 };

    partieCalme(&partie);
    deplacerProjectile(&b, &partie.carte);
    VERIFIER_EGAL_FLOAT(b.x, 100, 0.01f);
    VERIFIER_EGAL_INT(b.duree, 10);
}

/* Partie 3 */
void testLaBouleEclabousseUnPassant(void) {
    Partie partie;
    Projectile b = { 1, 0, 0, 0, 0, 10 };
    Pieton *pP;

    partieCalme(&partie);
    pP = &partie.pietons[3];
    pP->actif = 1;
    pP->etat = PIETON_FLANE;
    pP->couleur = 0;
    pP->x = partie.joueur.x + 100;
    pP->y = partie.joueur.y;
    b.x = pP->x - 5;
    b.y = pP->y;
    toucherCible(&partie, &b);
    VERIFIER(!b.actif, "la boule doit disparaître");
    VERIFIER_EGAL_INT(pP->etat, PIETON_ETOURDI);
    VERIFIER_EGAL_INT(pP->couleur, COULEUR_PEINTURE);
}

void testLaBouleToucheUnVehicule(void) {
    Partie partie;
    Projectile b = { 1, 0, 0, 0, 0, 10 };
    Vehicule *pV;

    partieCalme(&partie);
    pV = &partie.vehicules[2];
    initialiserVehicule(pV, MODELE_BERLINE, ROLE_GAREE, partie.joueur.x + 200, partie.joueur.y, 0);
    pV->couleur = 1;
    b.x = pV->x;
    b.y = pV->y;
    toucherCible(&partie, &b);
    VERIFIER(!b.actif, "la boule doit disparaître");
    VERIFIER(pV->couleur != 1, "la voiture doit être repeinte");   /* repeinte */
}

void testPasDeCibleRienNeSePasse(void) {
    Partie partie;
    Projectile b = { 1, 0, 0, 0, 0, 10 };
    Vehicule *pV;

    partieCalme(&partie);
    pV = &partie.vehicules[0];   /* la voiture du héros ne compte pas */
    initialiserVehicule(pV, MODELE_BERLINE, ROLE_JOUEUR, partie.joueur.x, partie.joueur.y, 0);
    partie.joueur.indiceVehicule = 0;
    pV->couleur = 1;
    b.x = pV->x;
    b.y = pV->y;
    toucherCible(&partie, &b);
    VERIFIER(b.actif, "la boule doit rester active");
    VERIFIER_EGAL_INT(pV->couleur, 1);
}

/* Partie 4 */
void testLaPoliceEstAveuglee(void) {
    Partie partie;
    Vehicule *pV;

    partieCalme(&partie);
    pV = &partie.vehicules[1];
    initialiserVehicule(pV, MODELE_POLICE, ROLE_POLICE, 500, 500, 0);
    peindreVehicule(&partie, 1);
    VERIFIER_EGAL_INT(pV->etourdi, DUREE_ETOURDI);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 1);
    peindreVehicule(&partie, 1);                      /* déjà aveuglée : pas d'étoile de plus */
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 1);
}

void testLAutomobilisteSArrete(void) {
    Partie partie;
    Vehicule *pV;

    partieCalme(&partie);
    pV = &partie.vehicules[1];
    initialiserVehicule(pV, MODELE_BERLINE, ROLE_TRAFIC, 500, 500, 0);
    pV->couleur = NB_COULEURS_VEHICULE - 1;
    peindreVehicule(&partie, 1);
    VERIFIER(pV->attente > 0, "l'automobiliste doit s'arrêter");
    VERIFIER_EGAL_INT(pV->couleur, 0);                /* la couleur « fait le tour » */
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 0);
}

void testLaPoliceAveugleeUneDeuxiemeFois(void) {
    Partie partie;
    Vehicule *pV;

    partieCalme(&partie);
    pV = &partie.vehicules[1];
    initialiserVehicule(pV, MODELE_POLICE, ROLE_POLICE, 500, 500, 0);
    peindreVehicule(&partie, 1);
    pV->etourdi = 0;                                  /* elle a fini d'essuyer son pare-brise */
    peindreVehicule(&partie, 1);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 2);
    VERIFIER_EGAL_INT(pV->etourdi, DUREE_ETOURDI);
}

/* Partie 5 : le garage de peinture */

/* Place le héros dans une berline de couleur 2, sur une case de garage, avec argent $ et 3 étoiles. */
Vehicule * herosAuGarage(Partie *pPartie, int argent) {
    Vehicule *pV = &pPartie->vehicules[NB_MAX_VEHICULES - 1];
    int ligne, colonne;

    srand(42);
    initialiserPartie(pPartie);
    trouverCaseAuHasard(&pPartie->carte, CASE_GARAGE, &ligne, &colonne);
    initialiserVehicule(pV, MODELE_BERLINE, ROLE_JOUEUR, centreDeCase(colonne), centreDeCase(ligne), 0);
    pV->couleur = 2;
    pPartie->joueur.indiceVehicule = NB_MAX_VEHICULES - 1;
    pPartie->argent = argent;
    ajouterEtoiles(&pPartie->recherche, 3);
    return pV;
}

void testGarageRepeintLaVoiture(void) {
    Partie partie;
    Vehicule *pV = herosAuGarage(&partie, 500);

    verifierGaragePeinture(&partie);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 0);
    VERIFIER_EGAL_INT(partie.argent, 500 - PRIX_PEINTURE);
    VERIFIER(pV->couleur != 2, "la voiture doit changer de couleur");
    VERIFIER(pV->couleur >= 0 && pV->couleur < NB_COULEURS_VEHICULE, "une couleur qui existe");
}

void testGarageSansAssezDArgent(void) {
    Partie partie;
    Vehicule *pV = herosAuGarage(&partie, PRIX_PEINTURE - 1);

    verifierGaragePeinture(&partie);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 3);
    VERIFIER_EGAL_INT(partie.argent, PRIX_PEINTURE - 1);
    VERIFIER_EGAL_INT(pV->couleur, 2);
}

void testGarageNeFaitPasPayerDeuxFois(void) {
    Partie partie;

    herosAuGarage(&partie, 500);
    verifierGaragePeinture(&partie);
    verifierGaragePeinture(&partie);        /* plus d'étoiles : on ne paie pas deux fois */
    VERIFIER_EGAL_INT(partie.argent, 500 - PRIX_PEINTURE);
}

void testPasDeGarageAPied(void) {
    Partie partie;

    herosAuGarage(&partie, 500);
    partie.joueur.indiceVehicule = -1;     /* le héros est descendu de sa voiture */
    verifierGaragePeinture(&partie);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 3);
    VERIFIER_EGAL_INT(partie.argent, 500);
}

int main(void) {
    LANCER_TEST(testTirDevantLeHeros);
    LANCER_TEST(testTirDansUneCaseLibre);
    LANCER_TEST(testTirTableauPlein);
    LANCER_TEST(testTirDepuisUneVoitureQuiRoule);
    LANCER_TEST(testLaBouleAvance);
    LANCER_TEST(testLaBouleRetombe);
    LANCER_TEST(testLaBouleSEcraseSurUnMur);
    LANCER_TEST(testUneBouleInactiveNeBougePas);
    LANCER_TEST(testLaBouleEclabousseUnPassant);
    LANCER_TEST(testLaBouleToucheUnVehicule);
    LANCER_TEST(testPasDeCibleRienNeSePasse);
    LANCER_TEST(testLaPoliceEstAveuglee);
    LANCER_TEST(testLAutomobilisteSArrete);
    LANCER_TEST(testLaPoliceAveugleeUneDeuxiemeFois);
    LANCER_TEST(testGarageRepeintLaVoiture);
    LANCER_TEST(testGarageSansAssezDArgent);
    LANCER_TEST(testGarageNeFaitPasPayerDeuxFois);
    LANCER_TEST(testPasDeGarageAPied);
    return BILAN_TESTS();
}

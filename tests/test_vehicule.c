/*
 * test_vehicule.c — bloc C : les véhicules.
 *
 * Bloc vérifié : C   (voir PROGRESSION.md)
 */
#include <math.h>
#include "mini_test.h"
#include "partie.h"
#include "outils.h"

/* Une berline sur la route horizontale de la ligne 13, tournée vers l'est. */
void preparer(Carte *pCarte, Vehicule *pVehicule) {
    chargerCarte(pCarte);
    initialiserVehicule(pVehicule, MODELE_BERLINE, ROLE_JOUEUR, centreDeCase(16), centreDeCase(13), 0);
}

/* Partie 1 */
void testPlusProcheDansLaDistance(void) {
    Vehicule v[3];

    initialiserVehicule(&v[0], MODELE_BERLINE, ROLE_GAREE, 100, 100, 0);
    initialiserVehicule(&v[1], MODELE_BERLINE, ROLE_GAREE, 130, 100, 0);
    initialiserVehicule(&v[2], MODELE_BERLINE, ROLE_GAREE, 112, 100, 0);
    v[2].actif = 0;   /* le plus proche, mais inactif : à ignorer */
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 3, 112, 100, 40), 0);
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 3, 115, 100, 40), 0);   /* égalité : le premier */
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 3, 125, 100, 40), 1);
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 3, 500, 500, 40), -1);
}

void testAucunVehiculeDisponible(void) {
    Vehicule v[2];

    initialiserVehicule(&v[0], MODELE_BERLINE, ROLE_GAREE, 100, 100, 0);
    initialiserVehicule(&v[1], MODELE_BERLINE, ROLE_GAREE, 110, 100, 0);
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 0, 100, 100, 40), -1);   /* tableau vide (0 case utilisée) */
    v[0].actif = 0;
    v[1].actif = 0;
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 2, 100, 100, 40), -1);   /* que des inactifs */
    v[1].actif = 1;
    VERIFIER_EGAL_INT(trouverVehiculeLePlusProche(v, 2, 100, 100, 10), 1);    /* pile à la distance max : accepté */
}

/* Une partie sans autre véhicule qu'une berline garée à droite du héros, à distance dx (pixels). */
void partieAvecUneBerline(Partie *pPartie, float dx) {
    int i;

    srand(42);
    initialiserPartie(pPartie);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        pPartie->vehicules[i].actif = 0;
    }
    initialiserVehicule(&pPartie->vehicules[4], MODELE_BERLINE, ROLE_GAREE, pPartie->joueur.x + dx, pPartie->joueur.y, 0);
}

void testMonterPuisDescendre(void) {
    Partie partie;

    partieAvecUneBerline(&partie, 50);
    prendreOuQuitterVehicule(&partie);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, 4);
    VERIFIER_EGAL_INT(partie.vehicules[4].role, ROLE_JOUEUR);
    VERIFIER_EGAL_INT(partie.recherche.etoiles, 0);           /* une voiture garée : personne n'a rien vu */

    partie.vehicules[4].vitesse = 5;                          /* on ne saute pas d'une voiture qui roule */
    prendreOuQuitterVehicule(&partie);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, 4);

    partie.vehicules[4].vitesse = 0;
    prendreOuQuitterVehicule(&partie);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, -1);
    VERIFIER_EGAL_INT(partie.vehicules[4].role, ROLE_GAREE);
    VERIFIER(distanceAuVehicule(&partie.vehicules[4], partie.joueur.x, partie.joueur.y) > 0,
             "le héros descend à côté de la voiture, pas dedans");
}

void testTropLoinPourMonter(void) {
    Partie partie;

    partieAvecUneBerline(&partie, DISTANCE_MAX_MONTEE + 40);
    prendreOuQuitterVehicule(&partie);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, -1);
}

/* Partie 2 */
void testAccelerationLimitee(void) {
    Carte carte;
    Vehicule v;
    int i;

    preparer(&carte, &v);
    for (i = 0; i < 60; i++) {
        piloterVehicule(&v, 1, 0, 0, 0, &carte);
    }
    VERIFIER_EGAL_FLOAT(v.vitesse, caracteristiquesModele(MODELE_BERLINE).vitesseMax, 0.001);
}

void testFreinagePuisMarcheArriere(void) {
    Carte carte;
    Vehicule v;
    int i;

    preparer(&carte, &v);
    v.vitesse = 3;
    for (i = 0; i < 200; i++) {
        piloterVehicule(&v, 0, 1, 0, 0, &carte);
    }
    VERIFIER_EGAL_FLOAT(v.vitesse, -0.4f * caracteristiquesModele(MODELE_BERLINE).vitesseMax, 0.001);
}

void testFrottement(void) {
    Carte carte;
    Vehicule v;

    preparer(&carte, &v);
    v.vitesse = 3;
    piloterVehicule(&v, 0, 0, 0, 0, &carte);
    VERIFIER_EGAL_FLOAT(v.vitesse, 3 * (1 - FROTTEMENT), 0.001);
}

/* Partie 3 */
void testNeTournePasALArret(void) {
    Carte carte;
    Vehicule v;

    preparer(&carte, &v);
    piloterVehicule(&v, 0, 0, 0, 1, &carte);
    VERIFIER_EGAL_FLOAT(v.angle, 0, 0.0001);
}

void testTourneEnRoulantEtAvanceSelonLAngle(void) {
    Carte carte;
    Vehicule v;
    float x0, y0;

    preparer(&carte, &v);
    v.vitesse = 3;
    piloterVehicule(&v, 0, 0, 0, 1, &carte);
    VERIFIER(v.angle > 0, "à droite, l'angle augmente (l'axe y va vers le bas)");
    v.angle = (float) (M_PI / 2);      /* plein sud */
    x0 = v.x;
    y0 = v.y;
    v.vitesse = 2;
    piloterVehicule(&v, 1, 0, 0, 0, &carte);
    VERIFIER_EGAL_FLOAT(v.x, x0, 0.001);
    VERIFIER(v.y > y0, "vers le sud, y augmente");
}

void testVolantInverseEnMarcheArriere(void) {
    Vehicule v;

    initialiserVehicule(&v, MODELE_BERLINE, ROLE_JOUEUR, 500, 500, 0);
    v.vitesse = 5;
    tournerVehicule(&v, 0, 1);                 /* en avant, à droite : l'angle augmente */
    VERIFIER(v.angle > 0, "en marche avant, tourner à droite augmente l'angle");
    v.angle = 0;
    v.vitesse = -2;
    tournerVehicule(&v, 0, 1);                 /* en arrière : le volant agit à l'envers */
    VERIFIER(v.angle < 0, "en marche arrière, le volant agit à l'envers");
    VERIFIER_EGAL_FLOAT(v.vitesse, -2, 0.001); /* tourner ne change pas la vitesse */
}

/* Partie 4 */
void testLeNezDansLeMur(void) {
    Carte carte;
    Vehicule v;
    float x = centreDeCase(6);
    float y = centreDeCase(2);   /* sur le trottoir de la ligne 2 ; bâtiment à la ligne 3 */

    chargerCarte(&carte);
    initialiserVehicule(&v, MODELE_BERLINE, ROLE_JOUEUR, x, y, 0);
    VERIFIER_EGAL_INT(positionLibreVehicule(&carte, &v, x, y, 0), 1);                    /* le long du trottoir : libre */
    VERIFIER_EGAL_INT(positionLibreVehicule(&carte, &v, x, y, (float) (M_PI / 2)), 0);   /* le nez dans l'immeuble */
    VERIFIER_EGAL_INT(positionLibreVehicule(&carte, &v, x, centreDeCase(1), (float) (M_PI / 2)), 1);   /* sur la route, nez vers le trottoir */
}

void testCollisionAvecUnBatiment(void) {
    Carte carte;
    Vehicule v;
    int i, choc = 0, rebond = 0;

    chargerCarte(&carte);
    /* Sur la route de la ligne 1, nez vers le sud : trottoir à la ligne 2, bâtiment à la ligne 3. */
    initialiserVehicule(&v, MODELE_BERLINE, ROLE_JOUEUR, centreDeCase(6), centreDeCase(1), (float) (M_PI / 2));
    VERIFIER(positionLibreVehicule(&carte, &v, v.x, v.y, v.angle), "la position de départ doit être libre");
    v.vitesse = 6;
    for (i = 0; i < 20; i++) {
        choc += piloterVehicule(&v, 0, 0, 0, 0, &carte);
        rebond += v.vitesse < 0;
        VERIFIER(positionLibreVehicule(&carte, &v, v.x, v.y, v.angle), "le véhicule ne doit jamais entrer dans le bâtiment");
    }
    VERIFIER(rebond > 0, "le véhicule rebondit");
    VERIFIER_EGAL_INT(choc, 1);
}

void testModelesDifferents(void) {
    VERIFIER(caracteristiquesModele(MODELE_SPORT).vitesseMax > caracteristiquesModele(MODELE_BERLINE).vitesseMax, "sport > berline");
    VERIFIER(caracteristiquesModele(MODELE_CAMIONNETTE).vitesseMax < caracteristiquesModele(MODELE_BERLINE).vitesseMax, "camionnette < berline");
    VERIFIER(caracteristiquesModele(MODELE_CAMIONNETTE).longueur > caracteristiquesModele(MODELE_BERLINE).longueur, "camionnette plus longue");
}

void testPanne(void) {
    Carte carte;
    Vehicule v;
    int i;

    preparer(&carte, &v);
    v.degats = DEGATS_MAX;
    for (i = 0; i < 30; i++) {
        piloterVehicule(&v, 1, 0, 0, 0, &carte);
    }
    VERIFIER_EGAL_FLOAT(v.vitesse, 0, 0.001);
}

void testCollisionEntreDeuxVehicules(void) {
    Carte carte;
    Vehicule a, b;

    chargerCarte(&carte);
    initialiserVehicule(&a, MODELE_BERLINE, ROLE_JOUEUR, centreDeCase(16), centreDeCase(13), 0);
    initialiserVehicule(&b, MODELE_BERLINE, ROLE_TRAFIC, centreDeCase(16) + 60, centreDeCase(13), 0);   /* juste devant */
    a.vitesse = 8;
    VERIFIER_EGAL_INT(resoudreCollisionVehicules(&a, &b, &carte), 1);
    VERIFIER(distance(a.x, a.y, b.x, b.y) > 60, "les véhicules ont été écartés");
    VERIFIER(a.degats > 0 && b.degats > 0, "les deux sont abîmés");
}

void testPasDeChocEntreDeuxVoies(void) {   /* le piège : deux voitures côte à côte sur deux voies voisines */
    Carte carte;
    Vehicule a, b;

    chargerCarte(&carte);
    initialiserVehicule(&a, MODELE_CAMIONNETTE, ROLE_TRAFIC, centreDeCase(16), centreDeCase(12), (float) M_PI);
    initialiserVehicule(&b, MODELE_CAMIONNETTE, ROLE_TRAFIC, centreDeCase(16), centreDeCase(13), 0);
    VERIFIER_EGAL_INT(resoudreCollisionVehicules(&a, &b, &carte), 0);
    VERIFIER_EGAL_FLOAT(a.y, centreDeCase(12), 0.001);   /* personne n'a bougé */
}

void testPetitChocSansDegats(void) {   /* on se frôle à 1 pixel par image : on s'écarte, sans dégâts */
    Carte carte;
    Vehicule a, b;

    chargerCarte(&carte);
    initialiserVehicule(&a, MODELE_BERLINE, ROLE_JOUEUR, centreDeCase(16), centreDeCase(13), 0);
    initialiserVehicule(&b, MODELE_BERLINE, ROLE_GAREE, centreDeCase(16) + 80, centreDeCase(13), 0);
    a.vitesse = 1;
    VERIFIER_EGAL_INT(resoudreCollisionVehicules(&a, &b, &carte), 0);
    VERIFIER_EGAL_INT(a.degats, 0);
    VERIFIER_EGAL_INT(b.degats, 0);
    VERIFIER(distance(a.x, a.y, b.x, b.y) > 80, "les véhicules ont quand même été écartés");
    VERIFIER_EGAL_FLOAT(a.vitesse, 0.5f, 0.001);   /* chacun perd la moitié de sa vitesse */
}

void testDistanceALaCarrosserie(void) {
    Vehicule v;

    initialiserVehicule(&v, MODELE_BERLINE, ROLE_GAREE, 500, 500, 0);   /* 84 x 40, vers l'est */
    VERIFIER_EGAL_FLOAT(distanceAuVehicule(&v, 500, 500), 0, 0.001);       /* au centre */
    VERIFIER_EGAL_FLOAT(distanceAuVehicule(&v, 500, 530), 10, 0.01);      /* 30 px au sud : 30 - 20 */
    VERIFIER_EGAL_FLOAT(distanceAuVehicule(&v, 552, 500), 10, 0.01);      /* devant : 52 - 42 */
}

int main(void) {
    LANCER_TEST(testPlusProcheDansLaDistance);
    LANCER_TEST(testAccelerationLimitee);
    LANCER_TEST(testFreinagePuisMarcheArriere);
    LANCER_TEST(testFrottement);
    LANCER_TEST(testNeTournePasALArret);
    LANCER_TEST(testTourneEnRoulantEtAvanceSelonLAngle);
    LANCER_TEST(testVolantInverseEnMarcheArriere);
    LANCER_TEST(testLeNezDansLeMur);
    LANCER_TEST(testCollisionAvecUnBatiment);
    LANCER_TEST(testModelesDifferents);
    LANCER_TEST(testPanne);
    LANCER_TEST(testCollisionEntreDeuxVehicules);
    LANCER_TEST(testPasDeChocEntreDeuxVoies);
    LANCER_TEST(testPetitChocSansDegats);
    LANCER_TEST(testDistanceALaCarrosserie);
    LANCER_TEST(testAucunVehiculeDisponible);
    LANCER_TEST(testMonterPuisDescendre);
    LANCER_TEST(testTropLoinPourMonter);
    return BILAN_TESTS();
}

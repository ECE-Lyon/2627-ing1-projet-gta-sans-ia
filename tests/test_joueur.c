/*
 * test_joueur.c — bloc B : le héros à pied.
 *
 * Bloc vérifié : B   (voir PROGRESSION.md)
 */
#include <math.h>
#include "mini_test.h"
#include "joueur.h"
#include "outils.h"

Entrees aucuneTouche(void) {
    Entrees e = { 0, 0, 0, 0, 0, 0 };
    return e;
}

/* Partie 1 : avancer et reculer */
void testAvancerDansLaDirectionDuRegard(void) {
    Carte carte;
    Joueur joueur;
    Entrees e = aucuneTouche();
    float xDepart;

    chargerCarte(&carte);
    initialiserJoueur(&joueur, LIGNE_DEPART, COLONNE_DEPART);   /* tourné vers l'est */
    xDepart = joueur.x;
    e.haut = 1;
    deplacerJoueurAPied(&joueur, &e, &carte);
    VERIFIER_EGAL_FLOAT(joueur.x, xDepart + VITESSE_PIETON, 0.001);
    VERIFIER_EGAL_FLOAT(joueur.y, centreDeCase(LIGNE_DEPART), 0.001);
}

void testReculerDeuxFoisMoinsVite(void) {
    Carte carte;
    Joueur joueur;
    Entrees e = aucuneTouche();
    float xDepart;

    chargerCarte(&carte);
    initialiserJoueur(&joueur, LIGNE_DEPART, COLONNE_DEPART);
    xDepart = joueur.x;
    e.bas = 1;
    deplacerJoueurAPied(&joueur, &e, &carte);
    VERIFIER_EGAL_FLOAT(joueur.x, xDepart - VITESSE_PIETON / 2, 0.001);
}

void testAvancerEnDiagonale(void) {
    Carte carte;
    Joueur joueur;
    Entrees e = aucuneTouche();
    float x0, y0;

    chargerCarte(&carte);
    initialiserJoueur(&joueur, LIGNE_DEPART, COLONNE_DEPART);
    joueur.angle = (float) (M_PI / 4);   /* vers le sud-est */
    x0 = joueur.x;
    y0 = joueur.y;
    e.haut = 1;
    deplacerJoueurAPied(&joueur, &e, &carte);
    VERIFIER_EGAL_FLOAT(distance(x0, y0, joueur.x, joueur.y), VITESSE_PIETON, 0.01);   /* même vitesse qu'en ligne droite */
    VERIFIER(joueur.x > x0 && joueur.y > y0, "vers le sud-est, x et y augmentent");
}

/* Parties 1 et 3 : ne pas traverser les murs */
void testNeTraversePasLesBatiments(void) {
    Carte carte;
    Joueur joueur;
    Entrees e = aucuneTouche();
    int i;

    chargerCarte(&carte);
    initialiserJoueur(&joueur, 2, 6);   /* trottoir, juste au-dessus d'un pâté de maisons (ligne 3) */
    joueur.angle = (float) (M_PI / 2);  /* face au sud, donc face au bâtiment */
    e.haut = 1;
    for (i = 0; i < 100; i++) {
        deplacerJoueurAPied(&joueur, &e, &carte);
    }
    VERIFIER(zoneLibre(&carte, joueur.x, joueur.y, TAILLE_HEROS / 2.0f), "le héros doit rester sur des cases praticables");
    VERIFIER(joueur.y + TAILLE_HEROS / 2.0f <= caseVersPixel(3), "le héros ne doit pas entrer dans le bâtiment");
}

void testGlisseLeLongDuMur(void) {
    Carte carte;
    Joueur joueur;
    Entrees e = aucuneTouche();
    float xDepart;
    int i;

    chargerCarte(&carte);
    initialiserJoueur(&joueur, 2, 6);
    joueur.angle = (float) (M_PI / 4);  /* vers le sud-est : le sud est bloqué par le bâtiment */
    xDepart = joueur.x;
    e.haut = 1;
    for (i = 0; i < 30; i++) {
        deplacerJoueurAPied(&joueur, &e, &carte);
    }
    VERIFIER(joueur.x > xDepart + 40, "bloqué au sud, le héros doit continuer à avancer vers l'est");
}

/* Partie 2 : les cases praticables */
void testCasesPraticables(void) {
    VERIFIER_EGAL_INT(estPraticable(CASE_ROUTE), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_TROTTOIR), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_CABINE), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_BATIMENT), 0);
    VERIFIER_EGAL_INT(estPraticable(CASE_EAU), 0);
    VERIFIER_EGAL_INT(estPraticable(CASE_ARBRE), 0);
    VERIFIER_EGAL_INT(estPraticable(CASE_INCONNUE), 0);   /* hors de la carte */
}

void testPlacesRailsEtGarages(void) {
    VERIFIER_EGAL_INT(estPraticable(CASE_PLACE), 1);      /* Bellecour : on marche dessus */
    VERIFIER_EGAL_INT(estPraticable(CASE_HERBE), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_PARKING), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_GARAGE), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_RECELEUR), 1);
    VERIFIER_EGAL_INT(estPraticable(CASE_RAIL), 0);       /* les voies ferrées : interdit */
}

void testTypeDeCaseAuPixel(void) {
    Carte carte;

    chargerCarte(&carte);
    VERIFIER_EGAL_INT(typeDeCaseAuPixel(&carte, centreDeCase(6), centreDeCase(2)), CASE_TROTTOIR);
    VERIFIER_EGAL_INT(typeDeCaseAuPixel(&carte, centreDeCase(6), caseVersPixel(3)), CASE_BATIMENT);       /* premier pixel du bâtiment */
    VERIFIER_EGAL_INT(typeDeCaseAuPixel(&carte, centreDeCase(6), caseVersPixel(3) - 1), CASE_TROTTOIR);   /* le pixel juste avant */
    VERIFIER_EGAL_INT(typeDeCaseAuPixel(&carte, -1, 10), CASE_INCONNUE);                                    /* hors de la carte */
}

/* Partie 3 : les murs */
void testZoneLibreAuBordDUnImmeuble(void) {
    Carte carte;
    float y = centreDeCase(2);              /* trottoir de la ligne 2 ; bâtiment à partir de la ligne 3 */
    float bord = caseVersPixel(3);          /* premier pixel du bâtiment */

    chargerCarte(&carte);
    VERIFIER_EGAL_INT(zoneLibre(&carte, centreDeCase(6), y, 10), 1);
    VERIFIER_EGAL_INT(zoneLibre(&carte, centreDeCase(6), bord - 11, 10), 1);   /* le bas du carré s'arrête juste avant */
    VERIFIER_EGAL_INT(zoneLibre(&carte, centreDeCase(6), bord - 10, 10), 0);   /* un seul pixel dans le mur : bloqué */
    VERIFIER_EGAL_INT(zoneLibre(&carte, -5, -5, 10), 0);                       /* hors de la carte */
}

void testBloqueContreUnMurDeFace(void) {
    Carte carte;
    Joueur joueur;
    float yDepart;

    chargerCarte(&carte);
    initialiserJoueur(&joueur, 2, 6);   /* trottoir ; bâtiment juste en dessous (ligne 3) */
    joueur.y = caseVersPixel(3) - TAILLE_HEROS / 2.0f - 1;   /* collé au mur */
    yDepart = joueur.y;
    VERIFIER_EGAL_INT(avancerSansTraverserLesMurs(&joueur, 0, 5, &carte), 0);   /* vers le sud : bloqué */
    VERIFIER_EGAL_FLOAT(joueur.y, yDepart, 0.001);
    VERIFIER_EGAL_INT(avancerSansTraverserLesMurs(&joueur, 0, -5, &carte), 1);  /* vers le nord : libre */
    VERIFIER_EGAL_FLOAT(joueur.y, yDepart - 5, 0.001);
}

/* Partie 4 : la caméra */
void testCameraSurLaCible(void) {
    float cx = 0, cy = 0, angle = 0;

    mettreAJourCamera(&cx, &cy, &angle, 1000, 800, 0);
    VERIFIER_EGAL_FLOAT(cx, 1000, 0.001);
    VERIFIER_EGAL_FLOAT(cy, 800, 0.001);
}

void testCameraTourneEnDouceur(void) {
    float cx = 0, cy = 0, angle = 0;

    mettreAJourCamera(&cx, &cy, &angle, 0, 0, 1);
    VERIFIER_EGAL_FLOAT(angle, LISSAGE_CAMERA, 0.0001);   /* une partie seulement de l'écart */
}

void testCameraPrendLePlusCourtChemin(void) {   /* le piège : de 170° à -170°, on tourne de 20°, pas de 340° */
    float cx = 0, cy = 0;
    float angle = (float) (170 * M_PI / 180);
    float cible = (float) (-170 * M_PI / 180);
    int i;

    mettreAJourCamera(&cx, &cy, &angle, 0, 0, cible);
    VERIFIER(angle > 170 * M_PI / 180 || angle < -170 * M_PI / 180, "la caméra doit tourner du côté le plus court");
    for (i = 0; i < 200; i++) {
        mettreAJourCamera(&cx, &cy, &angle, 0, 0, cible);
    }
    VERIFIER_EGAL_FLOAT(angle, cible, 0.001);
}

/* Partie 5 : tourner et s'animer */
void testTourner(void) {
    Joueur joueur;
    Entrees e = aucuneTouche();

    initialiserJoueur(&joueur, LIGNE_DEPART, COLONNE_DEPART);
    e.droite = 1;
    tournerJoueur(&joueur, &e);
    VERIFIER_EGAL_FLOAT(joueur.angle, ROTATION_PIETON, 0.0001);
    e.droite = 0;
    e.gauche = 1;
    tournerJoueur(&joueur, &e);
    tournerJoueur(&joueur, &e);
    VERIFIER_EGAL_FLOAT(joueur.angle, -ROTATION_PIETON, 0.0001);
}

void testAngleResteEntreMoinsPiEtPi(void) {
    Joueur joueur;
    Entrees e = aucuneTouche();
    int i;

    initialiserJoueur(&joueur, LIGNE_DEPART, COLONNE_DEPART);
    e.droite = 1;
    for (i = 0; i < 1000; i++) {
        tournerJoueur(&joueur, &e);
    }
    VERIFIER(joueur.angle >= -M_PI && joueur.angle <= M_PI, "l'angle doit rester entre -PI et PI");
}

void testAnimation(void) {
    Joueur joueur;
    int i;

    initialiserJoueur(&joueur, LIGNE_DEPART, COLONNE_DEPART);
    for (i = 0; i < IMAGES_PAR_PAS; i++) {
        animerJoueur(&joueur, 1);
    }
    VERIFIER_EGAL_INT(joueur.imageAnimation, 1);
    VERIFIER_EGAL_INT(joueur.enMouvement, 1);
    animerJoueur(&joueur, 0);
    VERIFIER_EGAL_INT(joueur.imageAnimation, 0);
    VERIFIER_EGAL_INT(joueur.enMouvement, 0);
}

int main(void) {
    LANCER_TEST(testAvancerDansLaDirectionDuRegard);
    LANCER_TEST(testReculerDeuxFoisMoinsVite);
    LANCER_TEST(testAvancerEnDiagonale);
    LANCER_TEST(testNeTraversePasLesBatiments);
    LANCER_TEST(testGlisseLeLongDuMur);
    LANCER_TEST(testCasesPraticables);
    LANCER_TEST(testZoneLibreAuBordDUnImmeuble);
    LANCER_TEST(testPlacesRailsEtGarages);
    LANCER_TEST(testTypeDeCaseAuPixel);
    LANCER_TEST(testBloqueContreUnMurDeFace);
    LANCER_TEST(testCameraSurLaCible);
    LANCER_TEST(testCameraTourneEnDouceur);
    LANCER_TEST(testCameraPrendLePlusCourtChemin);
    LANCER_TEST(testTourner);
    LANCER_TEST(testAngleResteEntreMoinsPiEtPi);
    LANCER_TEST(testAnimation);
    return BILAN_TESTS();
}

/*
 * test_mission.c — bloc E : les missions.
 *
 * Bloc vérifié : E   (voir PROGRESSION.md)
 */
#include <stdlib.h>
#include <string.h>
#include "mini_test.h"
#include "partie.h"
#include "outils.h"

/* Prépare une partie et tire des missions jusqu'à obtenir le type voulu (100 essais au plus :
 * un test ne doit jamais tourner sans fin, même si genererMission n'est pas encore écrite). */
void preparerMission(Partie *pPartie, TypeMission type) {
    int essai;

    srand(42);
    initialiserPartie(pPartie);
    for (essai = 0; essai < 100; essai++) {
        genererMission(&pPartie->mission, &pPartie->carte, pPartie->joueur.x, pPartie->joueur.y);
        if (pPartie->mission.type == type) {
            return;
        }
    }
    pPartie->mission.type = type;   /* genererMission ne tire jamais ce type : les vérifications échoueront */
}

void placerHeros(Partie *pPartie, int ligne, int colonne) {
    pPartie->joueur.x = centreDeCase(colonne);
    pPartie->joueur.y = centreDeCase(ligne);
}

/* Partie 1 */
void testUneCabineSonneAuDepart(void) {
    Partie partie;

    srand(42);
    initialiserPartie(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_AUCUNE);
    VERIFIER_EGAL_INT(typeDeCase(&partie.carte, partie.mission.ligneCabine, partie.mission.colonneCabine), CASE_CABINE);
}

void testMissionMalletteCoherente(void) {
    Partie partie;
    Mission *m = &partie.mission;

    preparerMission(&partie, MISSION_MALLETTE);
    VERIFIER_EGAL_INT(m->etat, MISSION_ALLER_DEPART);
    VERIFIER_EGAL_INT(typeDeCase(&partie.carte, m->ligneDepart, m->colonneDepart), CASE_TROTTOIR);
    VERIFIER_EGAL_INT(typeDeCase(&partie.carte, m->ligneArrivee, m->colonneArrivee), CASE_TROTTOIR);
    VERIFIER(m->ligneDepart != m->ligneArrivee || m->colonneDepart != m->colonneArrivee, "départ et arrivée différents");
    VERIFIER(m->recompense >= 100, "au moins 100 $");
    VERIFIER(m->imagesRestantes > 15 * IMAGES_PAR_SECONDE, "un chrono raisonnable");
}

void testMissionVoitureCoherente(void) {
    Partie partie;
    Mission *m = &partie.mission;

    preparerMission(&partie, MISSION_VOITURE);
    VERIFIER_EGAL_INT(typeDeCase(&partie.carte, m->ligneArrivee, m->colonneArrivee), CASE_RECELEUR);
    VERIFIER(m->modeleDemande >= MODELE_BERLINE && m->modeleDemande <= MODELE_CAMIONNETTE, "jamais une voiture de police");
}

void testLesDeuxTypesSortentAuHasard(void) {
    Partie partie;
    int i, nbMallettes = 0, horsDistance = 0;
    float d;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < 40; i++) {
        genererMission(&partie.mission, &partie.carte, partie.joueur.x, partie.joueur.y);
        if (partie.mission.type == MISSION_MALLETTE) {
            nbMallettes++;
            d = distance(centreDeCase(partie.mission.colonneDepart), centreDeCase(partie.mission.ligneDepart),
                         partie.joueur.x, partie.joueur.y);
            horsDistance += d < 12 * TAILLE_CASE || d > 40 * TAILLE_CASE;   /* la ville est grande : pas trop loin */
        }
    }
    VERIFIER(nbMallettes > 5 && nbMallettes < 35, "les deux types de missions doivent sortir");
    VERIFIER_EGAL_INT(horsDistance, 0);
}

/* Partie 2 : la machine à états */
void testDecrocherLaCabine(void) {
    Partie partie;

    srand(42);
    initialiserPartie(&partie);
    placerHeros(&partie, partie.mission.ligneCabine, partie.mission.colonneCabine);
    mettreAJourMission(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_ALLER_DEPART);
}

void testMalletteDuDebutALaFin(void) {
    Partie partie;
    int recompense;

    preparerMission(&partie, MISSION_MALLETTE);
    recompense = partie.mission.recompense;
    placerHeros(&partie, partie.mission.ligneDepart, partie.mission.colonneDepart);
    mettreAJourMission(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_ALLER_ARRIVEE);
    placerHeros(&partie, partie.mission.ligneArrivee, partie.mission.colonneArrivee);
    mettreAJourMission(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_REUSSIE);
    VERIFIER_EGAL_INT(partie.argent, recompense);
    VERIFIER_EGAL_INT(partie.multiplicateur, 2);
}

void testVoitureLivreeChezLeReceleur(void) {
    Partie partie;
    Vehicule *pV;

    preparerMission(&partie, MISSION_VOITURE);
    pV = &partie.vehicules[NB_MAX_VEHICULES - 1];
    initialiserVehicule(pV, partie.mission.modeleDemande, ROLE_JOUEUR,
                        centreDeCase(partie.mission.colonneArrivee), centreDeCase(partie.mission.ligneArrivee), 0);
    pV->degats = 50;
    partie.joueur.indiceVehicule = NB_MAX_VEHICULES - 1;
    placerHeros(&partie, partie.mission.ligneArrivee, partie.mission.colonneArrivee);
    mettreAJourMission(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_ALLER_ARRIVEE);
    mettreAJourMission(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_REUSSIE);
    VERIFIER_EGAL_INT(partie.argent, recompenseVoiture(partie.mission.recompense, 50));
    VERIFIER_EGAL_INT(pV->actif, 0);
    VERIFIER_EGAL_INT(partie.joueur.indiceVehicule, -1);
}

/* Partie 3 */
void testChronoEcoule(void) {
    Partie partie;

    preparerMission(&partie, MISSION_MALLETTE);
    partie.multiplicateur = 3;
    partie.mission.imagesRestantes = 1;
    mettreAJourMission(&partie);
    VERIFIER_EGAL_INT(partie.mission.etat, MISSION_ECHOUEE);
    VERIFIER_EGAL_INT(partie.multiplicateur, 1);
}

void testPenaliteDesChocs(void) {
    Mission m;
    int i;

    m.type = MISSION_MALLETTE;
    m.etat = MISSION_ALLER_DEPART;
    m.recompense = 500;
    penaliserChoc(&m);
    VERIFIER_EGAL_INT(m.recompense, 500);   /* pas encore la mallette : pas de pénalité */
    m.etat = MISSION_ALLER_ARRIVEE;
    penaliserChoc(&m);
    VERIFIER_EGAL_INT(m.recompense, 450);
    for (i = 0; i < 200; i++) {
        penaliserChoc(&m);
    }
    VERIFIER_EGAL_INT(m.recompense, 10);    /* jamais moins de 10 $ */
}

void testRecompenseVoitureSelonDegats(void) {
    VERIFIER_EGAL_INT(recompenseVoiture(400, 0), 400);
    VERIFIER_EGAL_INT(recompenseVoiture(400, 50), 200);
    VERIFIER_EGAL_INT(recompenseVoiture(400, DEGATS_MAX), 0);
}

/* Partie 3 (suite) */
void testSecondesRestantesArrondiesAuDessus(void) {
    Mission m;

    m.imagesRestantes = IMAGES_PAR_SECONDE + 1;
    VERIFIER_EGAL_INT(secondesRestantes(&m), 2);
    m.imagesRestantes = IMAGES_PAR_SECONDE;
    VERIFIER_EGAL_INT(secondesRestantes(&m), 1);
    m.imagesRestantes = 0;
    VERIFIER_EGAL_INT(secondesRestantes(&m), 0);
}

/* Partie 4 : les textes */
void testConsigneMallette(void) {
    Partie partie;
    char texte[NB_MAX_CARACTERES_MESSAGE];

    preparerMission(&partie, MISSION_MALLETTE);
    texteConsigne(&partie, texte, NB_MAX_CARACTERES_MESSAGE);
    VERIFIER(strstr(texte, "mallette") != NULL, "la consigne parle de la mallette");
}

void testConsigneVoitureNommeLeModele(void) {
    Partie partie;
    char texte[NB_MAX_CARACTERES_MESSAGE];

    preparerMission(&partie, MISSION_VOITURE);
    partie.mission.modeleDemande = MODELE_CAMIONNETTE;
    texteConsigne(&partie, texte, NB_MAX_CARACTERES_MESSAGE);
    VERIFIER(strstr(texte, nomModele(MODELE_CAMIONNETTE)) != NULL, "la consigne nomme le modèle demandé");
}

/* Partie 5 : la cabine et l'objectif */
void testObjectifMallette(void) {
    Partie partie;
    float x, y;

    preparerMission(&partie, MISSION_MALLETTE);
    VERIFIER_EGAL_INT(objectifMission(&partie, &x, &y), 1);
    VERIFIER_EGAL_INT(pixelVersCase(x), partie.mission.colonneDepart);
    VERIFIER_EGAL_INT(pixelVersCase(y), partie.mission.ligneDepart);
}

void testCabineProcheDuHeros(void) {
    Partie partie;
    int i, ancienneL, ancienneC, loin = 0, pareil = 0;

    srand(42);
    initialiserPartie(&partie);
    for (i = 0; i < 20; i++) {
        ancienneL = partie.mission.ligneCabine;
        ancienneC = partie.mission.colonneCabine;
        choisirCabine(&partie.mission, &partie.carte, partie.joueur.x, partie.joueur.y);
        VERIFIER_EGAL_INT(typeDeCase(&partie.carte, partie.mission.ligneCabine, partie.mission.colonneCabine), CASE_CABINE);
        loin += distance(centreDeCase(partie.mission.colonneCabine), centreDeCase(partie.mission.ligneCabine),
                         partie.joueur.x, partie.joueur.y) >= 45 * TAILLE_CASE;
        pareil += partie.mission.ligneCabine == ancienneL && partie.mission.colonneCabine == ancienneC;
    }
    VERIFIER_EGAL_INT(loin, 0);     /* toujours une cabine proche du héros */
    VERIFIER_EGAL_INT(pareil, 0);   /* jamais deux fois de suite la même */
}

void testConsigneSelonLEtat(void) {
    Partie partie;
    char texte[NB_MAX_CARACTERES_MESSAGE];
    char nombre[20];

    preparerMission(&partie, MISSION_MALLETTE);
    partie.mission.etat = MISSION_AUCUNE;
    texteConsigne(&partie, texte, NB_MAX_CARACTERES_MESSAGE);
    VERIFIER(strstr(texte, "cabine") != NULL, "sans mission, la consigne parle de la cabine");
    partie.mission.etat = MISSION_ALLER_ARRIVEE;
    texteConsigne(&partie, texte, NB_MAX_CARACTERES_MESSAGE);
    snprintf(nombre, sizeof nombre, "%d", partie.mission.recompense);
    VERIFIER(strstr(texte, nombre) != NULL, "en livraison, la consigne affiche la récompense");
    texteConsigne(&partie, texte, 6);            /* un tableau trop petit : on coupe, sans déborder */
    VERIFIER((int) strlen(texte) <= 5, "le texte ne déborde jamais du tableau");
}

void testObjectifVoitureLaPlusProche(void) {
    Partie partie;
    float x, y;
    int i;

    preparerMission(&partie, MISSION_VOITURE);
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        partie.vehicules[i].actif = 0;
    }
    partie.mission.modeleDemande = MODELE_SPORT;
    VERIFIER_EGAL_INT(objectifMission(&partie, &x, &y), 0);   /* aucune voiture de sport en ville */
    initialiserVehicule(&partie.vehicules[2], MODELE_SPORT, ROLE_GAREE, partie.joueur.x + 900, partie.joueur.y, 0);
    initialiserVehicule(&partie.vehicules[5], MODELE_SPORT, ROLE_GAREE, partie.joueur.x + 300, partie.joueur.y, 0);
    initialiserVehicule(&partie.vehicules[7], MODELE_BERLINE, ROLE_GAREE, partie.joueur.x + 100, partie.joueur.y, 0);
    VERIFIER_EGAL_INT(objectifMission(&partie, &x, &y), 1);
    VERIFIER_EGAL_FLOAT(x, partie.joueur.x + 300, 0.01f);   /* la plus proche du BON modèle */
}

int main(void) {
    LANCER_TEST(testUneCabineSonneAuDepart);
    LANCER_TEST(testMissionMalletteCoherente);
    LANCER_TEST(testMissionVoitureCoherente);
    LANCER_TEST(testLesDeuxTypesSortentAuHasard);
    LANCER_TEST(testDecrocherLaCabine);
    LANCER_TEST(testMalletteDuDebutALaFin);
    LANCER_TEST(testVoitureLivreeChezLeReceleur);
    LANCER_TEST(testChronoEcoule);
    LANCER_TEST(testPenaliteDesChocs);
    LANCER_TEST(testRecompenseVoitureSelonDegats);
    LANCER_TEST(testSecondesRestantesArrondiesAuDessus);
    LANCER_TEST(testConsigneMallette);
    LANCER_TEST(testConsigneVoitureNommeLeModele);
    LANCER_TEST(testObjectifMallette);
    LANCER_TEST(testCabineProcheDuHeros);
    LANCER_TEST(testConsigneSelonLEtat);
    LANCER_TEST(testObjectifVoitureLaPlusProche);
    return BILAN_TESTS();
}

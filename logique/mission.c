/*
 * mission.c — ÉTAPE 3 (bloc E) : les missions.
 */
#include <stdio.h>
#include "mission.h"
#include "partie.h"
#include "vehicule.h"
#include "outils.h"

/* ===== Préparation ===== */

/* (fonction interne) Choisit une cabine qui sonne, différente de la précédente si possible. */
void choisirCabine(Mission *pMission, const Carte *pCarte) {
    int essai;
    int ligne = pMission->ligneCabine;
    int colonne = pMission->colonneCabine;

    for (essai = 0; essai < 20; essai++) {
        if (trouverCaseAuHasard(pCarte, CASE_CABINE, &ligne, &colonne)
            && (ligne != pMission->ligneCabine || colonne != pMission->colonneCabine)) {
            break;
        }
    }
    pMission->ligneCabine = ligne;
    pMission->colonneCabine = colonne;
}

void initialiserMission(Mission *pMission, const Carte *pCarte) {
    pMission->etat = MISSION_AUCUNE;
    pMission->type = MISSION_MALLETTE;
    pMission->ligneCabine = -1;
    pMission->colonneCabine = -1;
    choisirCabine(pMission, pCarte);
    pMission->ligneDepart = pMission->ligneCabine;
    pMission->colonneDepart = pMission->colonneCabine;
    pMission->ligneArrivee = pMission->ligneCabine;
    pMission->colonneArrivee = pMission->colonneCabine;
    pMission->modeleDemande = MODELE_BERLINE;
    pMission->recompense = 0;
    pMission->imagesRestantes = 0;
    pMission->compteurResultat = 0;
}

/* (fonction interne) Tire une case de trottoir à au moins distanceMin pixels du point (x, y). */
void trottoirAuHasardLoinDe(const Carte *pCarte, float x, float y, float distanceMin, int *pLigne, int *pColonne) {
    int essai;

    for (essai = 0; essai < 100; essai++) {
        trouverCaseAuHasard(pCarte, CASE_TROTTOIR, pLigne, pColonne);
        if (distance(x, y, centreDeCase(*pColonne), centreDeCase(*pLigne)) >= distanceMin) {
            return;
        }
    }
}

/* ===== Partie 1 : générer une mission ===== */

/* ===== TODO(etudiant) — Bloc E — Partie 1 : Une mission au hasard ============================================
 * But       : Tirer une nouvelle mission (une chance sur deux pour chaque type) et passer à l'état MISSION_ALLER_DEPART.
 *             - MISSION_MALLETTE : départ sur un trottoir à au moins 12 cases du héros, arrivée sur un trottoir à au
 *               moins 20 cases du départ. Récompense : 100 $ + 10 $ par case (entière) entre départ et arrivée.
 *               Chrono (en images) : (distance héros->départ + distance départ->arrivée) / 5, plus 15 secondes.
 *             - MISSION_VOITURE : modèle demandé au hasard (berline, sport ou camionnette) ; départ et arrivée = la case
 *               du receleur. Récompense : 400 $ (berline), 700 $ (sport), 500 $ (camionnette). Chrono : 100 secondes.
 * Reçoit    : pMission (modifiée), la carte, la position du héros (pixels).
 * Renvoie   : rien.
 * Exemples  : mallette avec départ et arrivée à 25 cases l'un de l'autre -> récompense 350 $
 *             voiture de sport -> 700 $, chrono 100 * IMAGES_PAR_SECONDE
 * Pistes    : Fonctions utiles : hasardPourcentage, hasardEntre, trottoirAuHasardLoinDe, trouverCaseAuHasard, distance.
 *             N'oubliez pas compteurResultat = 0.
 * Tests     : tests/test_mission.c -> testMissionMalletteCoherente, testMissionVoitureCoherente, testMalletteDuDebutALaFin
 * Indices   : docs/indices/bloc-E.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
void genererMission(Mission *pMission, const Carte *pCarte, float joueurX, float joueurY) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pMission;
    (void) pCarte;
    (void) joueurX;
    (void) joueurY;
}

/* ===== Partie 3 : chrono et récompenses ===== */

/* ===== TODO(etudiant) — Bloc E — Partie 3 : Chrono et récompenses ============================================
 * But       : avancerChrono : retire une image au chrono (s'il en reste) ; renvoie 1 seulement à l'image où il arrive à 0.
 *             penaliserChoc : pendant la livraison d'une mallette (seulement), un choc retire 10 % de la récompense
 *             (division entière), sans descendre sous 10 $.
 *             recompenseVoiture : une voiture intacte rapporte toute la récompense, une voiture en panne (DEGATS_MAX)
 *             rien : récompense * (DEGATS_MAX - dégâts) / DEGATS_MAX (dégâts bornés entre 0 et DEGATS_MAX).
 *             secondesRestantes : le chrono en secondes, arrondi AU-DESSUS (pour afficher 0:01 jusqu'au bout).
 * Reçoit    : pMission (modifiée pour les deux premières), recompense en $, degats entre 0 et DEGATS_MAX.
 * Renvoie   : voir ci-dessus.
 * Exemples  : chrono 1 -> avancerChrono renvoie 1 et le chrono vaut 0 ; chrono 0 -> renvoie 0
 *             récompense 300, choc pendant la livraison -> 270 ; récompense 10 -> reste 10
 *             recompenseVoiture(400, 0) -> 400 ; recompenseVoiture(400, DEGATS_MAX) -> 0
 *             secondesRestantes : 1 image -> 1 s ; IMAGES_PAR_SECONDE images -> 1 s ; une de plus -> 2 s
 * Pistes    : Comment arrondir une division entière au-dessus sans float ? (Essayez (a + b - 1) / b.)
 * Tests     : tests/test_mission.c -> testChronoEcoule, testPenaliteDesChocs, testRecompenseVoitureSelonDegats, testSecondesRestantesArrondiesAuDessus
 * Indices   : docs/indices/bloc-E.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
int avancerChrono(Mission *pMission) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pMission;
    return 0;
}

/* TODO(etudiant) — Bloc E — Partie 3 (même spécification que avancerChrono) */
void penaliserChoc(Mission *pMission) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pMission;
}

/* TODO(etudiant) — Bloc E — Partie 3 (même spécification que avancerChrono) */
int recompenseVoiture(int recompense, int degats) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) recompense;
    (void) degats;
    return 0;
}

/* ===== Partie 4 : ce qu'on affiche ===== */

/* TODO(etudiant) — Bloc E — Partie 3 (même spécification que avancerChrono) */
int secondesRestantes(const Mission *pMission) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pMission;
    return 0;
}

/* TODO(etudiant) — Bloc E — Partie 4 (même spécification que texteConsigne) */
int objectifMission(const Partie *pPartie, float *pX, float *pY) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) pX;
    (void) pY;
    return 0;
}

/* ===== TODO(etudiant) — Bloc E — Partie 4 : Consigne et objectif =============================================
 * But       : texteConsigne : écrit dans texte la consigne affichée en bas de l'écran, selon l'état de la mission :
 *               aucune -> parle de la cabine ; aller au départ -> « Récupérez la mallette » ou « Empruntez une <modèle> » ;
 *               aller à l'arrivée -> « Livrez la mallette (<récompense> $) » ou « Livrez la <modèle> chez le receleur » ;
 *               réussie, ratée -> un petit mot. Le texte ne doit JAMAIS dépasser tailleTexte caractères (avec le '\0').
 *             objectifMission : écrit dans *pX, *pY la position de l'objectif actuel (la cabine, le départ, l'arrivée ; pour
 *             une mission voiture à l'état ALLER_DEPART : la voiture du bon modèle la plus proche du héros).
 * Reçoit    : La partie (non modifiée), un tableau de caractères et sa taille ; ou deux pointeurs de float (modifiés).
 * Renvoie   : texteConsigne : rien. objectifMission : 1 s'il y a un objectif, 0 sinon (aucune voiture du bon
 *             modèle, ou mission terminée).
 * Exemples  : mission mallette en livraison, récompense 350 -> « Livrez la mallette (350 $) »
 *             aucune mission -> objectif = centre de la case de la cabine, renvoie 1
 * Pistes    : snprintf(texte, tailleTexte, "...%d...", valeur) écrit sans jamais déborder.
 *             nomModele(modele) donne le nom d'un modèle. Un switch sur l'état, dans les deux fonctions.
 * Tests     : tests/test_mission.c -> testConsigneEtObjectif, testConsigneSelonLEtat, testObjectifVoitureLaPlusProche
 * Indices   : docs/indices/bloc-E.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
void texteConsigne(const Partie *pPartie, char texte[], int tailleTexte) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    if (tailleTexte > 0) {
        texte[0] = '\0';   /* texte vide */
    }
}

/* ===== Partie 2 : la machine à états ===== */

/* (fonction interne) Mission réussie : on encaisse, avec le multiplicateur. */
void reussirMission(Partie *pPartie, int gain) {
    char texte[NB_MAX_CARACTERES_MESSAGE];
    int gainTotal = gain * pPartie->multiplicateur;

    pPartie->argent += gainTotal;
    snprintf(texte, NB_MAX_CARACTERES_MESSAGE, "Mission réussie ! +%d $ (x%d)", gainTotal, pPartie->multiplicateur);
    afficherMessage(pPartie, texte);
    pPartie->multiplicateur = borner(pPartie->multiplicateur + 1, 1, MULTIPLICATEUR_MAX);
    pPartie->mission.etat = MISSION_REUSSIE;
    pPartie->mission.compteurResultat = DUREE_RESULTAT_MISSION;
}

/* (fonction interne) Mission ratée : le multiplicateur retombe à 1. */
void echouerMission(Partie *pPartie, const char *raison) {
    afficherMessage(pPartie, raison);
    pPartie->multiplicateur = 1;
    pPartie->mission.etat = MISSION_ECHOUEE;
    pPartie->mission.compteurResultat = DUREE_RESULTAT_MISSION;
}

/* ===== TODO(etudiant) — Bloc E — Partie 2 : La machine à états ===============================================
 * But       : Faire avancer la mission d'une image, selon son état :
 *             - MISSION_AUCUNE : si le héros est À PIED sur la case de la cabine, genererMission + message ;
 *             - MISSION_ALLER_DEPART : mallette à moins de DISTANCE_ARRIVEE -> ALLER_ARRIVEE ; mission voiture et le héros
 *               conduit le bon modèle -> ALLER_ARRIVEE ; sinon, si le chrono est écoulé (avancerChrono) -> mission ratée ;
 *             - MISSION_ALLER_ARRIVEE : mission voiture sans le bon véhicule -> retour à ALLER_DEPART ; à l'arrivée ->
 *               réussite (mallette : la récompense ; voiture : recompenseVoiture selon les dégâts, puis la voiture
 *               disparaît et le héros repart à pied) ; sinon chrono ;
 *             - MISSION_REUSSIE / MISSION_ECHOUEE : compteurResultat diminue ; à 0, une nouvelle cabine sonne.
 * Reçoit    : pPartie (modifiée).
 * Renvoie   : rien.
 * Exemples  : héros à pied sur la cabine -> état MISSION_ALLER_DEPART
 *             mallette récupérée puis héros à l'arrivée -> argent augmenté, état MISSION_REUSSIE
 * Pistes    : Fonctions utiles : vehiculeDuHeros, positionHerosX/Y, reussirMission, echouerMission, choisirCabine,
 *             afficherMessage, nomModele. Un switch sur l'état, un cas par état.
 * Tests     : tests/test_mission.c -> testDecrocherLaCabine, testMalletteDuDebutALaFin, testVoitureLivreeChezLeReceleur
 * Indices   : docs/indices/bloc-E.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
void mettreAJourMission(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

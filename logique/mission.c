/*
 * mission.c — bloc E : les missions.
 */
#include <stdio.h>
#include "mission.h"
#include "partie.h"
#include "vehicule.h"
#include "outils.h"

/* ===== Partie 5 : la cabine qui sonne ===== */

/* ===== TODO(etudiant) — Bloc E — Partie 5 : La cabine et la flèche ===========================================
 * But       : choisirCabine : choisir au hasard la cabine qui sonne (une case CASE_CABINE), à moins de 45 cases du héros
 *             (la ville est grande !) et différente de la précédente. Au plus 60 essais : si on n'a rien trouvé, on garde
 *             la dernière cabine tirée.
 *             objectifMission : écrit dans *pX, *pY la position de l'objectif actuel, que la flèche jaune montre :
 *               aucune mission -> la cabine ; aller au départ -> le départ (mallette) ou, pour une mission voiture, la
 *               voiture du bon modèle la plus proche du héros ; aller à l'arrivée -> l'arrivée ; mission finie -> rien.
 * Reçoit    : choisirCabine : pMission (modifiée : ligneCabine, colonneCabine), la carte, la position du héros (pixels).
 *             objectifMission : la partie (non modifiée), deux pointeurs de float (modifiés).
 * Renvoie   : choisirCabine : rien. objectifMission : 1 s'il y a un objectif, 0 sinon (aucune voiture du bon modèle,
 *             ou mission terminée).
 * Exemples  : héros au départ, 20 appels de choisirCabine -> toujours une cabine à moins de 45 cases, jamais deux fois la même
 *             aucune mission -> *pX, *pY = centre de la case de la cabine, renvoie 1
 *             mission voiture de sport, sportives à 900 et 300 pixels, berline à 100 -> la sportive à 300 pixels
 * Pistes    : trouverCaseAuHasard (carte.h) tire une case d'un type donné. Quelles sont les trois conditions pour garder la cabine ?
 *             Pour la voiture la plus proche : même recherche du minimum qu'au bloc C.
 * Tests     : tests/test_mission.c -> testUneCabineSonneAuDepart, testCabineProcheDuHeros, testObjectifMallette, testObjectifVoitureLaPlusProche
 * Indices   : docs/indices/bloc-E.md (partie 5), à ouvrir niveau par niveau
 * ============================================================================================================== */
void choisirCabine(Mission *pMission, const Carte *pCarte, float herosX, float herosY) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) herosX;
    (void) herosY;
    trouverCaseAuHasard(pCarte, CASE_CABINE, &pMission->ligneCabine, &pMission->colonneCabine);   /* provisoire : n'importe laquelle */
}

/* ===== Préparation ===== */

void initialiserMission(Mission *pMission, const Carte *pCarte, float herosX, float herosY) {
    pMission->etat = MISSION_AUCUNE;
    pMission->type = MISSION_MALLETTE;
    pMission->ligneCabine = -1;
    pMission->colonneCabine = -1;
    choisirCabine(pMission, pCarte, herosX, herosY);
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
void trottoirAuHasardLoinDe(const Carte *pCarte, float x, float y, float distanceMin, float distanceMax,
                            int *pLigne, int *pColonne) {
    int essai;
    float d;

    /* On tire des cases dans le carré qui entoure le cercle de rayon distanceMax... */
    for (essai = 0; essai < 300; essai++) {
        caseAuHasardAutour(pixelVersCase(y), pixelVersCase(x), (int) (distanceMax / TAILLE_CASE), pLigne, pColonne);
        d = distance(x, y, centreDeCase(*pColonne), centreDeCase(*pLigne));
        if (typeDeCase(pCarte, *pLigne, *pColonne) == CASE_TROTTOIR && d >= distanceMin && d <= distanceMax) {
            return;
        }
    }
    /* ...et si on n'a rien trouvé (au bord de la carte, par exemple) : n'importe quel trottoir assez loin. */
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
 *             - MISSION_MALLETTE : départ sur un trottoir entre 12 et 40 cases du héros, arrivée sur un trottoir entre 20
 *               et 60 cases du départ (la ville est grande). Récompense : 100 $ + 10 $ par case (entière) entre départ et arrivée.
 *               Chrono (en images) : (distance héros->départ + distance départ->arrivée) / 5, plus 15 secondes.
 *             - MISSION_VOITURE : modèle demandé au hasard (berline, sport ou camionnette) ; départ et arrivée = la case
 *               du receleur. Récompense : 400 $ (berline), 700 $ (sport), 500 $ (camionnette). Chrono : 100 secondes.
 * Reçoit    : pMission (modifiée), la carte, la position du héros (pixels).
 * Renvoie   : rien.
 * Exemples  : mallette avec départ et arrivée à 25 cases l'un de l'autre -> récompense 350 $
 *             voiture de sport -> 700 $, chrono 100 * IMAGES_PAR_SECONDE
 * Pistes    : Fonctions utiles : hasardPourcentage, hasardEntre, trottoirAuHasardLoinDe, trouverCaseAuHasard, distance.
 *             N'oubliez pas compteurResultat = 0.
 * Tests     : tests/test_mission.c -> testMissionMalletteCoherente, testMissionVoitureCoherente, testLesDeuxTypesSortentAuHasard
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

/* TODO(etudiant) — Bloc E — Partie 5 (même spécification que choisirCabine) */
int objectifMission(const Partie *pPartie, float *pX, float *pY) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) pX;
    (void) pY;
    return 0;
}

/* ===== TODO(etudiant) — Bloc E — Partie 4 : Les textes de la consigne ========================================
 * But       : Écrire dans texte la consigne affichée en bas de l'écran, selon l'état de la mission :
 *               aucune -> parle de la cabine (« Une cabine sonne : allez décrocher ! ») ;
 *               aller au départ -> « Récupérez la mallette » ou « Empruntez une <modèle> » ;
 *               aller à l'arrivée -> « Livrez la mallette (<récompense> $) » ou « Livrez la <modèle> chez le receleur » ;
 *               réussie, ratée -> un petit mot. Le texte ne doit JAMAIS dépasser tailleTexte caractères (avec le '\0').
 *             Ces phrases sont des exemples : écrivez-les dans le ton de votre univers. Les tests vérifient seulement
 *             que la consigne contient : le mot « cabine » s'il n'y a pas de mission ; le mot « mallette » pour une mission
 *             mallette ; le nom du modèle demandé pour une mission voiture ; la récompense pendant une livraison.
 * Reçoit    : La partie (non modifiée), un tableau de caractères texte (modifié) et sa taille tailleTexte.
 * Renvoie   : rien (le texte est écrit dans le tableau).
 * Exemples  : mission mallette en livraison, récompense 350 -> « Livrez la mallette (350 $) »
 *             mission voiture, modèle MODELE_CAMIONNETTE, aller au départ -> « Empruntez une camionnette »
 *             tailleTexte = 6 -> au plus 5 lettres, puis '\0'
 * Pistes    : snprintf(texte, tailleTexte, "...%d...", valeur) écrit sans jamais déborder ; %s insère une chaîne.
 *             nomModele(modele) donne le nom d'un modèle. Un switch sur l'état, puis un if sur le type de mission.
 * Tests     : tests/test_mission.c -> testConsigneMallette, testConsigneVoitureNommeLeModele, testConsigneSelonLEtat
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

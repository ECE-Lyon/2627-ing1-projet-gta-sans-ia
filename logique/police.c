/*
 * police.c — ÉTAPE 3 (bloc F) : recherché !
 */
#include <stdio.h>
#include <math.h>
#include "police.h"
#include "partie.h"
#include "trafic.h"
#include "outils.h"

/* ===== Partie 1 : le niveau de recherche ===== */

void initialiserRecherche(Recherche *pRecherche) {
    pRecherche->etoiles = 0;
    pRecherche->compteurBaisse = 0;
    pRecherche->compteurArrestation = 0;
    pRecherche->compteurChocPolice = 0;
}

/* ===== TODO(etudiant) — Bloc F — Partie 1 : Les étoiles ======================================================
 * But       : ajouterEtoiles : ajoute (ou retire, si nombre < 0) des étoiles, entre 0 et ETOILES_MAX ; le compteur de
 *             baisse repart à 0 (la police est sur les dents).
 *             faireBaisserEtoiles : appelée à chaque image. Si le héros a des étoiles et que la police ne le voit pas, le
 *             compteur de baisse augmente ; au bout de DUREE_BAISSE_ETOILE images, une étoile en moins et le compteur
 *             repart à 0. S'il est vu (ou s'il n'a pas d'étoile), le compteur repart à 0.
 *             herosVuParLaPolice : 1 si une voiture de police active et NON aveuglée (etourdi == 0) est à moins de
 *             DISTANCE_VUE_POLICE du héros.
 * Reçoit    : pRecherche (modifiée), nombre, estVuParLaPolice (0/1) ; ou la partie (non modifiée).
 * Renvoie   : herosVuParLaPolice : 1 ou 0 ; les autres : rien.
 * Exemples  : 3 étoiles + 4 -> ETOILES_MAX (5) ; 2 étoiles - 10 -> 0
 *             2 étoiles, pas vu pendant DUREE_BAISSE_ETOILE images -> 1 étoile
 * Pistes    : Quelle fonction de la boîte à outils garde une valeur entre 0 et ETOILES_MAX ?
 * Tests     : tests/test_police.c -> testEtoilesBornees, testLesEtoilesBaissentQuandOnNEstPasVu, testEtreVuRemetLeCompteurAZero
 * Indices   : docs/indices/bloc-F.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
void ajouterEtoiles(Recherche *pRecherche, int nombre) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pRecherche;
    (void) nombre;
}

/* TODO(etudiant) — Bloc F — Partie 1 (même spécification que ajouterEtoiles) */
void faireBaisserEtoiles(Recherche *pRecherche, int estVuParLaPolice) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pRecherche;
    (void) estVuParLaPolice;
}

/* TODO(etudiant) — Bloc F — Partie 1 (même spécification que ajouterEtoiles) */
int herosVuParLaPolice(const Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    return 0;
}

/* ===== Partie 2 : les poursuivants ===== */

void calculerDistancesVersHeros(Partie *pPartie) {
    /* La « file d'attente » du parcours : les cases à traiter, numérotées ligne * NB_COLONNES + colonne. */
    int file[NB_LIGNES * NB_COLONNES];
    int debut = 0, fin = 0;
    int ligne, colonne, direction, voisineL, voisineC, numero, type;
    int deltaL[4] = { 0, 1, 0, -1 };
    int deltaC[4] = { 1, 0, -1, 0 };

    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            pPartie->distancesHeros[ligne][colonne] = -1;   /* pas encore atteinte */
        }
    }
    ligne = borner(pixelVersCase(pPartie->joueur.y), 0, NB_LIGNES - 1);
    colonne = borner(pixelVersCase(pPartie->joueur.x), 0, NB_COLONNES - 1);
    if (!estSurLaCarte(ligne, colonne)) {
        return;   /* (seulement si borner ou pixelVersCase ne sont pas encore écrites) */
    }
    pPartie->distancesHeros[ligne][colonne] = 0;
    file[fin] = ligne * NB_COLONNES + colonne;
    fin++;

    while (debut < fin) {
        numero = file[debut];   /* on retire la première case de la file */
        debut++;
        ligne = numero / NB_COLONNES;
        colonne = numero % NB_COLONNES;
        for (direction = 0; direction < 4; direction++) {
            voisineL = ligne + deltaL[direction];
            voisineC = colonne + deltaC[direction];
            type = typeDeCase(&pPartie->carte, voisineL, voisineC);
            /* Les voitures de police suivent les routes ; elles ne passent par les trottoirs et l'herbe
             * qu'à moins de 3 cases du héros (sinon elles se coinceraient dans les passages étroits). */
            if (estSurLaCarte(voisineL, voisineC) && estPraticable(type) && pPartie->distancesHeros[voisineL][voisineC] == -1
                && (type == CASE_ROUTE || type == CASE_PARKING || pPartie->distancesHeros[ligne][colonne] < 3)) {
                pPartie->distancesHeros[voisineL][voisineC] = pPartie->distancesHeros[ligne][colonne] + 1;
                file[fin] = voisineL * NB_COLONNES + voisineC;   /* on l'ajoute à la fin de la file */
                fin++;
            }
        }
    }
}

void calculerDistancesVersRoutes(Partie *pPartie) {
    int file[NB_LIGNES * NB_COLONNES];
    int debut = 0, fin = 0;
    int ligne, colonne, direction, voisineL, voisineC, numero, type;
    int deltaL[4] = { 0, 1, 0, -1 };
    int deltaC[4] = { 1, 0, -1, 0 };

    /* Parcours en largeur qui part de TOUTES les cases de route à la fois (distance 0). */
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            type = pPartie->carte.cases[ligne][colonne];
            if (type == CASE_ROUTE || type == CASE_PARKING) {
                pPartie->distancesRoute[ligne][colonne] = 0;
                file[fin] = ligne * NB_COLONNES + colonne;
                fin++;
            } else {
                pPartie->distancesRoute[ligne][colonne] = -1;
            }
        }
    }
    while (debut < fin) {
        numero = file[debut];
        debut++;
        ligne = numero / NB_COLONNES;
        colonne = numero % NB_COLONNES;
        for (direction = 0; direction < 4; direction++) {
            voisineL = ligne + deltaL[direction];
            voisineC = colonne + deltaC[direction];
            if (estSurLaCarte(voisineL, voisineC) && estPraticable(typeDeCase(&pPartie->carte, voisineL, voisineC))
                && pPartie->distancesRoute[voisineL][voisineC] == -1) {
                pPartie->distancesRoute[voisineL][voisineC] = pPartie->distancesRoute[ligne][colonne] + 1;
                file[fin] = voisineL * NB_COLONNES + voisineC;
                fin++;
            }
        }
    }
}

/* (fonction interne) Valeur de la carte des distances choisie (vers le héros, ou vers la route). */
int valeurDistance(const Partie *pPartie, int versLaRoute, int ligne, int colonne) {
    if (!estSurLaCarte(ligne, colonne)) {
        return -1;
    }
    return versLaRoute ? pPartie->distancesRoute[ligne][colonne] : pPartie->distancesHeros[ligne][colonne];
}

/* (fonction interne) « Descend » une carte des distances de nbPas cases depuis (*pLigne, *pColonne). */
void descendreDistances(const Partie *pPartie, int versLaRoute, int nbPas, int *pLigne, int *pColonne) {
    int pas, direction, voisineL, voisineC, meilleureL, meilleureC, valeur;
    int deltaL[4] = { 0, 1, 0, -1 };
    int deltaC[4] = { 1, 0, -1, 0 };

    for (pas = 0; pas < nbPas; pas++) {
        meilleureL = *pLigne;
        meilleureC = *pColonne;
        for (direction = 0; direction < 4; direction++) {
            voisineL = *pLigne + deltaL[direction];
            voisineC = *pColonne + deltaC[direction];
            valeur = valeurDistance(pPartie, versLaRoute, voisineL, voisineC);
            if (valeur >= 0 && valeur < valeurDistance(pPartie, versLaRoute, meilleureL, meilleureC)) {
                meilleureL = voisineL;
                meilleureC = voisineC;
            }
        }
        *pLigne = meilleureL;
        *pColonne = meilleureC;
    }
}

void pointDePassagePolice(const Partie *pPartie, const Vehicule *pVehicule, float *pX, float *pY) {
    int ligne = pixelVersCase(pVehicule->y);
    int colonne = pixelVersCase(pVehicule->x);
    int distanceHeros = valeurDistance(pPartie, 0, ligne, colonne);

    *pX = pPartie->joueur.x;   /* par défaut : droit sur le héros */
    *pY = pPartie->joueur.y;
    if (typeDeCase(&pPartie->carte, ligne, colonne) == CASE_INCONNUE || (distanceHeros >= 0 && distanceHeros <= 2)) {
        return;   /* hors carte, ou déjà tout près : on fonce */
    }
    if (distanceHeros >= 0) {
        descendreDistances(pPartie, 0, 2, &ligne, &colonne);   /* sur la route : on suit le chemin vers le héros */
    } else if (valeurDistance(pPartie, 1, ligne, colonne) > 0) {
        descendreDistances(pPartie, 1, 2, &ligne, &colonne);   /* sortie de la route : on y revient */
    } else {
        return;
    }
    *pX = centreDeCase(colonne);
    *pY = centreDeCase(ligne);
}

/* ===== TODO(etudiant) — Bloc F — Partie 2 : La police arrive =================================================
 * But       : Faire apparaître une voiture de police sur une voie (pas un carrefour), entre 16 et 30 cases du héros (hors
 *             de l'écran, mais pas trop loin), là où il n'y a pas déjà un véhicule à moins de 2,5 cases. Elle est tournée
 *             dans le sens de la voie. Au plus 60 essais.
 * Reçoit    : pPartie (modifiée : une case libre du tableau des véhicules).
 * Renvoie   : l'indice de la voiture de police, ou -1 (tableau plein, ou pas de place trouvée).
 * Exemples  : tableau des véhicules plein -> -1
 *             case tirée à 10 cases du héros -> trop près, autre essai
 * Pistes    : C'est très proche de apparitionVehiculeTrafic (bloc D) : relisez-la. Qu'est-ce qui change ?
 *             initialiserVehicule(pVehicule, MODELE_POLICE, ROLE_POLICE, x, y, angleDeDirection(voie)).
 * Tests     : tests/test_police.c -> testLaPoliceApparaitLoin, testPasDePoliceSansPlace, testLaPoliceSeRapproche
 * Indices   : docs/indices/bloc-F.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
int apparitionPolice(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    return -1;
}

void piloterPolice(Partie *pPartie, int indice) {
    Vehicule *pVehicule = &pPartie->vehicules[indice];
    float cibleX, cibleY, angleCible, ecart, d;
    int accelerer, freiner, virageSerre;

    pointDePassagePolice(pPartie, pVehicule, &cibleX, &cibleY);
    angleCible = angleVers(pVehicule->x, pVehicule->y, cibleX, cibleY);
    ecart = differenceAngles(pVehicule->angle, angleCible);   /* > 0 : la cible est à droite */
    d = distance(pVehicule->x, pVehicule->y, pPartie->joueur.x, pPartie->joueur.y);

    if (pPartie->recherche.etoiles == 0) {
        piloterVehicule(pVehicule, 0, pVehicule->vitesse > 0.2f, 0, 0, &pPartie->carte);   /* abandonne : s'arrête */
        return;
    }
    if (pVehicule->etourdi > 0) {
        /* Pare-brise couvert de peinture : le conducteur zigzague en roue libre. */
        pVehicule->etourdi--;
        piloterVehicule(pVehicule, 0, 0, (pPartie->nbImages / 20) % 2, !((pPartie->nbImages / 20) % 2), &pPartie->carte);
        return;
    }
    if (pVehicule->compteurManoeuvre > 0) {
        /* Coincé contre un mur : marche arrière en braquant pour remettre le nez vers le héros.
         * En marche arrière le volant agit à l'envers : on braque du côté OPPOSÉ à la cible. */
        pVehicule->compteurManoeuvre--;
        piloterVehicule(pVehicule, 0, 1, ecart > 0, ecart < 0, &pPartie->carte);
        return;
    }

    virageSerre = fabsf(ecart) > 0.8f;
    freiner = virageSerre && pVehicule->vitesse > 5.0f;   /* on ralentit avant un virage serré */
    accelerer = d > TAILLE_CASE && !freiner;
    piloterVehicule(pVehicule, accelerer, freiner, ecart < -0.15f, ecart > 0.15f, &pPartie->carte);

    /* Bloqué ? (on accélère mais on n'avance pas) : on lance une manœuvre. */
    if (accelerer && fabsf(pVehicule->vitesse) < 0.8f) {
        pVehicule->compteurBloque++;
    } else {
        pVehicule->compteurBloque = 0;
    }
    if (pVehicule->compteurBloque > 40) {
        pVehicule->compteurManoeuvre = 35;
        pVehicule->compteurBloque = 0;
    }
}

/* ===== Partie 3 : l'arrestation ===== */

/* ===== TODO(etudiant) — Bloc F — Partie 3 : L'arrestation ====================================================
 * But       : verifierArrestation : le héros est « coincé » si une voiture de police active et non aveuglée est à moins de
 *             DISTANCE_ARRESTATION de lui (à pied ; distanceAuVehicule), ou, s'il est en voiture, à moins de
 *             DISTANCE_ARRESTATION + la largeur de sa voiture alors qu'il roule à moins de 1,5. Coincé avec des étoiles :
 *             compteurArrestation + 1 ; sinon - 2 (sans descendre sous 0). À DUREE_ARRESTATION : état PARTIE_ARRESTATION,
 *             compteurEtat = 2 secondes, message « ARRÊTÉ ! ».
 *             appliquerArrestation (à la fin de l'animation) : une chance en moins, amende de la moitié de l'argent,
 *             recherche remise à zéro, voitures de police désactivées, voiture du héros à la fourrière (désactivée), héros
 *             replacé à la case de départ, mission en cours ratée, multiplicateur à 1. Plus de chance : PARTIE_TERMINEE ;
 *             sinon PARTIE_EN_COURS et message avec l'amende et les chances restantes.
 * Reçoit    : pPartie (modifiée).
 * Renvoie   : rien.
 * Exemples  : héros à pied, police à 10 pixels, 2 étoiles, pendant DUREE_ARRESTATION images -> PARTIE_ARRESTATION
 *             police aveuglée par la peinture -> pas d'arrestation
 *             1000 $, 3 chances -> 500 $, 2 chances
 * Pistes    : Fonctions utiles : vehiculeDuHeros, distanceAuVehicule, caracteristiquesModele, initialiserRecherche,
 *             initialiserJoueur, afficherMessage, snprintf.
 * Tests     : tests/test_police.c -> testArrestationAPied, testPasDArrestationSiLaPoliceEstAveuglee, testSanctionDeLArrestation, testFinDePartieSansChance
 * Indices   : docs/indices/bloc-F.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
void verifierArrestation(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* TODO(etudiant) — Bloc F — Partie 3 (même spécification que verifierArrestation) */
void appliquerArrestation(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* ===== Bonus : le garage de peinture ===== */

/* TODO(etudiant) — Bloc G — Partie 4 (même spécification que peindreVehicule) */
void verifierGaragePeinture(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* ===== Tout le bloc F, à chaque image ===== */

void mettreAJourPolice(Partie *pPartie) {
    int i;
    int nbPolice = 0;
    int voulu = borner(pPartie->recherche.etoiles, 0, NB_MAX_POLICE);   /* une voiture par étoile, 4 au maximum */

    faireBaisserEtoiles(&pPartie->recherche, herosVuParLaPolice(pPartie));
    if (pPartie->recherche.etoiles > 0 && pPartie->nbImages % 15 == 0) {
        calculerDistancesVersHeros(pPartie);   /* 4 fois par seconde suffit */
    }

    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (!pPartie->vehicules[i].actif || pPartie->vehicules[i].role != ROLE_POLICE) {
            continue;
        }
        if (pPartie->recherche.etoiles == 0
            && distance(pPartie->vehicules[i].x, pPartie->vehicules[i].y, pPartie->joueur.x, pPartie->joueur.y) > 20 * TAILLE_CASE) {
            pPartie->vehicules[i].actif = 0;   /* plus recherché et hors de vue : la voiture repart */
            continue;
        }
        nbPolice++;
        piloterPolice(pPartie, i);
    }
    if (nbPolice < voulu && pPartie->nbImages % 45 == 0) {
        apparitionPolice(pPartie);
    }
    verifierArrestation(pPartie);
    verifierGaragePeinture(pPartie);
}

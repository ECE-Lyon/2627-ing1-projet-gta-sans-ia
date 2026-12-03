/*
 * police.c — bloc F : recherché !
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
 * Tests     : tests/test_police.c -> testEtoilesBornees, testLesEtoilesBaissentQuandOnNEstPasVu, testEtreVuRemetLeCompteurAZero, testHerosVuParLaPolice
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

/* ===== Code fourni : les cartes des distances ===== */

/* La file d'attente du parcours ne contient que les cases à moins de DISTANCE_MAX_POURSUITE pas du héros :
 * il y en a au plus 2 * D * (D + 1) + 1 (un « losange » de rayon D). */
#define TAILLE_FILE_POURSUITE (2 * DISTANCE_MAX_POURSUITE * (DISTANCE_MAX_POURSUITE + 1) + 1)

void calculerDistancesVersHeros(Partie *pPartie) {
    /* La « file d'attente » du parcours : les cases à traiter, numérotées ligne * NB_COLONNES + colonne. */
    int file[TAILLE_FILE_POURSUITE];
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
        if (pPartie->distancesHeros[ligne][colonne] >= DISTANCE_MAX_POURSUITE) {
            continue;   /* assez loin : on ne va pas plus loin */
        }
        for (direction = 0; direction < 4; direction++) {
            voisineL = ligne + deltaL[direction];
            voisineC = colonne + deltaC[direction];
            type = typeDeCase(&pPartie->carte, voisineL, voisineC);
            /* Les voitures de police suivent les routes ; elles ne passent par les trottoirs et l'herbe
             * qu'à moins de 3 cases du héros (sinon elles se coinceraient dans les passages étroits). */
            if (estSurLaCarte(voisineL, voisineC) && estPraticable(type) && pPartie->distancesHeros[voisineL][voisineC] == -1
                && (type == CASE_ROUTE || type == CASE_PARKING || pPartie->distancesHeros[ligne][colonne] < 3)
                && fin < TAILLE_FILE_POURSUITE) {
                pPartie->distancesHeros[voisineL][voisineC] = (short) (pPartie->distancesHeros[ligne][colonne] + 1);
                file[fin] = voisineL * NB_COLONNES + voisineC;   /* on l'ajoute à la fin de la file */
                fin++;
            }
        }
    }
}

/* (fonction interne) Améliore la distance de la case (ligne, colonne) grâce à sa voisine (voisineL, voisineC).
 * Renvoie 1 si la distance a changé. */
int ameliorerDistanceRoute(Partie *pPartie, int ligne, int colonne, int voisineL, int voisineC) {
    short voisine;
    short *pCase = &pPartie->distancesRoute[ligne][colonne];

    if (!estSurLaCarte(voisineL, voisineC)) {
        return 0;
    }
    voisine = pPartie->distancesRoute[voisineL][voisineC];
    if (voisine >= 0 && (*pCase == -1 || voisine + 1 < *pCase)) {
        *pCase = (short) (voisine + 1);
        return 1;
    }
    return 0;
}

void calculerDistancesVersRoutes(Partie *pPartie) {
    int ligne, colonne, type, change;

    /* Distance 0 sur les routes, « inconnue » (-1) ailleurs. */
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            type = pPartie->carte.cases[ligne][colonne];
            pPartie->distancesRoute[ligne][colonne] = (type == CASE_ROUTE || type == CASE_PARKING) ? 0 : -1;
        }
    }
    /* On balaie la carte dans un sens (depuis les voisines du haut et de gauche), puis dans l'autre
     * (du bas et de droite), jusqu'à ce que plus rien ne change. Sans file d'attente : économe en mémoire. */
    do {
        change = 0;
        for (ligne = 0; ligne < NB_LIGNES; ligne++) {
            for (colonne = 0; colonne < NB_COLONNES; colonne++) {
                if (estPraticable(pPartie->carte.cases[ligne][colonne])) {
                    change = change + ameliorerDistanceRoute(pPartie, ligne, colonne, ligne - 1, colonne);
                    change = change + ameliorerDistanceRoute(pPartie, ligne, colonne, ligne, colonne - 1);
                }
            }
        }
        for (ligne = NB_LIGNES - 1; ligne >= 0; ligne--) {
            for (colonne = NB_COLONNES - 1; colonne >= 0; colonne--) {
                if (estPraticable(pPartie->carte.cases[ligne][colonne])) {
                    change = change + ameliorerDistanceRoute(pPartie, ligne, colonne, ligne + 1, colonne);
                    change = change + ameliorerDistanceRoute(pPartie, ligne, colonne, ligne, colonne + 1);
                }
            }
        }
    } while (change);
}

/* ===== Partie 3 : suivre la carte des distances ===== */

/* ===== TODO(etudiant) — Bloc F — Partie 3 : La poursuite =====================================================
 * But       : La police ne fonce pas à travers les immeubles : elle suit une « carte des distances » (déjà calculée par le
 *             code fourni : pour chaque case, le nombre de cases à parcourir par les routes pour rejoindre le héros, ou -1).
 *             valeurDistance : la valeur de la carte des distances en (ligne, colonne) : distancesHeros si versLaRoute vaut 0,
 *             distancesRoute (vers la route la plus proche) s'il vaut 1 ; -1 si la case est hors de la carte.
 *             descendreDistances : nbPas fois, passer de la case (*pLigne, *pColonne) à sa voisine (haut, bas, gauche,
 *             droite) dont la distance est la plus petite, sans jamais aller sur une case à -1 (inaccessible). Si aucune
 *             voisine n'est meilleure, on reste sur place.
 * Reçoit    : La partie (non modifiée), versLaRoute (0 ou 1), une case ; pour descendreDistances, nbPas et la case de
 *             départ (*pLigne, *pColonne), MODIFIÉE : à la fin, c'est la case d'arrivée.
 * Renvoie   : valeurDistance : un nombre de cases, ou -1. descendreDistances : rien.
 * Exemples  : distancesHeros[50][60] = 7 -> valeurDistance(partie, 0, 50, 60) -> 7 ; valeurDistance(partie, 0, -1, 60) -> -1
 *             chemin 4, 3, 2, 1, 0 de (50, 60) à (52, 62) : 2 pas depuis (50, 60) -> (50, 62) ; 10 pas de plus -> (52, 62)
 *             case à 5 entourée de cases à -1 sauf une voisine à 4 -> on va sur la 4, puis on n'en bouge plus
 * Pistes    : estSurLaCarte (carte.h) dit si une case existe. Pourquoi -1, « plus petit que tout », est-il un piège ?
 *             Comment parcourir les 4 voisines avec deux petits tableaux de décalages ?
 * Tests     : tests/test_police.c -> testValeurDistance, testDescendreLesDistances, testDescendreSansPasserParLesMurs, testLaPoliceSeRapproche
 * Indices   : docs/indices/bloc-F.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
int valeurDistance(const Partie *pPartie, int versLaRoute, int ligne, int colonne) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) versLaRoute;
    (void) ligne;
    (void) colonne;
    return -1;
}

/* TODO(etudiant) — Bloc F — Partie 3 (même spécification que valeurDistance) */
void descendreDistances(const Partie *pPartie, int versLaRoute, int nbPas, int *pLigne, int *pColonne) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) versLaRoute;
    (void) nbPas;
    (void) pLigne;
    (void) pColonne;
}

/* ===== Code fourni : où va la police ===== */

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

/* ===== Partie 2 : faire apparaître la police ===== */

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
 * Tests     : tests/test_police.c -> testLaPoliceApparaitLoin, testPasDePoliceSansPlace, testLaPoliceDansLeSensDeLaVoie
 * Indices   : docs/indices/bloc-F.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
int apparitionPolice(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    return -1;
}

/* ===== Code fourni : piloter une voiture de police ===== */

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

/* ===== Partie 4 : l'arrestation ===== */

/* ===== TODO(etudiant) — Bloc F — Partie 4 : L'arrestation ====================================================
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
 * Indices   : docs/indices/bloc-F.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
void verifierArrestation(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* TODO(etudiant) — Bloc F — Partie 4 (même spécification que verifierArrestation) */
void appliquerArrestation(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* ===== Bloc G — Partie 5 : le garage de peinture ===== */

/* ===== TODO(etudiant) — Bloc G — Partie 5 : Le garage de peinture ============================================
 * But       : Si le héros est EN VOITURE sur une case CASE_GARAGE et qu'il a des étoiles : s'il a au moins PRIX_PEINTURE $,
 *             il paie, ses étoiles tombent à 0 (compteur de baisse aussi), sa voiture change de couleur (au hasard, mais
 *             jamais la même) et est réparée (degats = 0), et un message le félicite ; sinon, un message rappelle le prix
 *             (seulement si aucun message n'est déjà affiché, sinon il clignoterait à chaque image).
 * Reçoit    : pPartie (modifiée : argent, recherche, véhicule du héros, message).
 * Renvoie   : rien.
 * Exemples  : au garage, en voiture de couleur 2, 500 $ et 3 étoiles -> 500 - PRIX_PEINTURE $, 0 étoile, couleur différente de 2
 *             au garage avec PRIX_PEINTURE - 1 $ -> rien ne change (sauf le message)
 *             deuxième passage : plus d'étoile -> on ne paie pas deux fois ; à pied au garage -> rien
 * Pistes    : Commencez par toutes les raisons de ne rien faire (un return pour chacune).
 *             Couleur différente au hasard : que vaut (couleur + hasardEntre(1, NB - 1)) % NB ?
 * Tests     : tests/test_peinture.c -> testGarageRepeintLaVoiture, testGarageSansAssezDArgent, testGarageNeFaitPasPayerDeuxFois, testPasDeGarageAPied
 * Indices   : docs/indices/bloc-G.md (partie 5), à ouvrir niveau par niveau
 * ============================================================================================================== */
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

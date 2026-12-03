/*
 * trafic.c — bloc D : la circulation (voies, carrefours, feux) et les voitures des habitants.
 */
#include <math.h>
#include "trafic.h"
#include "partie.h"
#include "outils.h"

/* ===== Outils de direction ===== */

int estRoute(const Carte *pCarte, int ligne, int colonne) {
    return typeDeCase(pCarte, ligne, colonne) == CASE_ROUTE;
}

int deltaLigne(int direction) {
    switch (direction) {
        case VOIE_SUD:  return 1;
        case VOIE_NORD: return -1;
        default:        return 0;
    }
}

int deltaColonne(int direction) {
    switch (direction) {
        case VOIE_EST:   return 1;
        case VOIE_OUEST: return -1;
        default:         return 0;
    }
}

float angleDeDirection(int direction) {
    /* EST = 0, SUD = PI/2, OUEST = PI, NORD = 3 PI/2 (ramené à -PI/2). */
    return differenceAngles(0, (float) direction * (float) M_PI / 2.0f);
}

/* ===== Partie 2 : les voies ===== */

/* ===== TODO(etudiant) — Bloc D — Partie 2 : Voies et carrefours ==============================================
 * But       : voieDeLaCase : le sens de circulation d'une case de route. Les routes font 2 cases de large et on roule
 *             à droite : sur une route horizontale, la rangée du haut va vers l'OUEST, celle du bas vers l'EST ; sur une
 *             route verticale, la colonne de gauche va vers le SUD, celle de droite vers le NORD. Si de la route
 *             continue au-delà des 2 rangées (une autre route croise), c'est un carrefour.
 *             choisirDirectionTrafic : dans un carrefour, choisir au hasard, parmi les directions possibles (tout droit
 *             si possible ; à droite et à gauche seulement si on n'a pas encore tourné), une direction qui mène à une
 *             voie dans le bon sens.
 * Reçoit    : La carte (non modifiée), une case (ligne, colonne), la direction actuelle (VOIE_EST...) et dejaTourne (0/1).
 * Renvoie   : voieDeLaCase : VOIE_AUCUNE (pas une route), VOIE_EST, VOIE_SUD, VOIE_OUEST, VOIE_NORD ou VOIE_CARREFOUR.
 *             choisirDirectionTrafic : une direction (VOIE_EST à VOIE_NORD).
 * Exemples  : case de route sans route au-dessus, avec route au-dessous et pas de route 2 cases plus bas -> VOIE_OUEST
 *             direction VOIE_EST (0) : à droite = VOIE_SUD (1), à gauche = VOIE_NORD (3), demi-tour = VOIE_OUEST (2)
 * Pistes    : Les directions valent 0 à 3 dans le sens des aiguilles d'une montre : que vaut (direction + 1) % 4 ?
 *             Fonctions utiles déjà écrites : estRoute, toutDroitPossible, sortieCorrecte, hasardEntre.
 * Tests     : tests/test_trafic.c -> testSensDeCirculation, testVirageAGaucheSeulementDepuisLaBonneCase, testChoixTouJoursAutorise
 * Indices   : docs/indices/bloc-D.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
int voieDeLaCase(const Carte *pCarte, int ligne, int colonne) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) ligne;
    (void) colonne;
    return VOIE_AUCUNE;
}

int sortieCorrecte(const Carte *pCarte, int ligne, int colonne, int direction) {
    int k, voie;

    for (k = 1; k <= 4; k++) {
        voie = voieDeLaCase(pCarte, ligne + k * deltaLigne(direction), colonne + k * deltaColonne(direction));
        if (voie != VOIE_CARREFOUR) {
            return voie == direction;   /* première case après le carrefour : bon sens ? */
        }
    }
    return 0;
}

/* Peut-on continuer tout droit ? Oui si la case suivante est une voie dans le bon sens,
 * ou un carrefour d'où l'on pourra ressortir (tout droit, ou en tournant si on n'a pas encore tourné). */
int toutDroitPossible(const Carte *pCarte, int ligne, int colonne, int direction, int dejaTourne) {
    int ligneSuivante = ligne + deltaLigne(direction);
    int colonneSuivante = colonne + deltaColonne(direction);
    int voie = voieDeLaCase(pCarte, ligneSuivante, colonneSuivante);

    if (voie == direction) {
        return 1;
    }
    if (voie != VOIE_CARREFOUR) {
        return 0;
    }
    if (sortieCorrecte(pCarte, ligneSuivante, colonneSuivante, direction)) {
        return 1;
    }
    return !dejaTourne && (sortieCorrecte(pCarte, ligneSuivante, colonneSuivante, (direction + 1) % 4)
                           || sortieCorrecte(pCarte, ligneSuivante, colonneSuivante, (direction + 3) % 4));
}

/* TODO(etudiant) — Bloc D — Partie 2 (même spécification que voieDeLaCase) */
int choisirDirectionTrafic(const Carte *pCarte, int ligne, int colonne, int direction, int dejaTourne) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) ligne;
    (void) colonne;
    (void) dejaTourne;
    return direction;
}

/* ===== Partie 3 : les feux ===== */

/* ===== TODO(etudiant) — Bloc D — Partie 3 : Les feux tricolores ==============================================
 * But       : couleurFeu : la couleur des feux au temps nbImages. Tous les feux sont synchronisés, sur un cycle de
 *             DUREE_CYCLE_FEUX = 12 secondes :
 *               axe horizontal : vert de 0 à 4 s, orange à 5 s, rouge de 6 à 11 s ;
 *               axe vertical   : rouge de 0 à 5 s, vert de 6 à 10 s, orange à 11 s.
 *             doitSArreterAuFeu : 1 si une voiture qui roule dans cette direction, sur la case (ligne, colonne), doit
 *             s'arrêter : sa case n'est PAS un carrefour (sinon elle est engagée : elle doit le dégager), la case suivante
 *             (dans sa direction) EST un carrefour, et le feu de son axe n'est pas vert (orange compris).
 * Reçoit    : couleurFeu : nbImages (images depuis le début de la partie), axeHorizontal (1 ou 0).
 *             doitSArreterAuFeu : la carte (non modifiée), la case, la direction (VOIE_EST...), nbImages.
 * Renvoie   : couleurFeu : FEU_VERT, FEU_ORANGE ou FEU_ROUGE. doitSArreterAuFeu : 1 ou 0.
 * Exemples  : couleurFeu(0, 1) -> FEU_VERT ; couleurFeu(5 * IMAGES_PAR_SECONDE, 1) -> FEU_ORANGE ;
 *             couleurFeu(12 * IMAGES_PAR_SECONDE, 0) -> FEU_ROUGE (le cycle recommence)
 *             voiture vers l'est en (109, 120), carrefour en colonne 121, à 7 s -> 1 (rouge) ; à 0 s -> 0 (vert)
 *             la même, déjà en (109, 121), dans le carrefour -> 0
 * Pistes    : Comment obtenir « la seconde dans le cycle » avec une division et un modulo ?
 *             Fonctions utiles : voieDeLaCase (partie 2), deltaLigne, deltaColonne (trafic.h). Est-ce qu'EST et OUEST sont sur le même axe ?
 * Tests     : tests/test_trafic.c -> testCycleDesFeux, testArretAuFeuRouge, testFeuDeLAutreAxe, testPasDArretHorsDuBord
 * Indices   : docs/indices/bloc-D.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
int couleurFeu(int nbImages, int axeHorizontal) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) nbImages;
    (void) axeHorizontal;
    return FEU_VERT;
}

/* TODO(etudiant) — Bloc D — Partie 3 (même spécification que couleurFeu) */
int doitSArreterAuFeu(const Carte *pCarte, int ligne, int colonne, int direction, int nbImages) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) ligne;
    (void) colonne;
    (void) direction;
    (void) nbImages;
    return 0;
}

/* ===== Partie 5 : la ville est grande ===== */

/* TODO(etudiant) — Bloc D — Partie 5 (même spécification que obstacleDevant) */
int tropLoinDuHeros(float x, float y, float herosX, float herosY) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) x;
    (void) y;
    (void) herosX;
    (void) herosY;
    return 0;
}

/* ===== Partie 1 : apparition des voitures ===== */

/* ===== TODO(etudiant) — Bloc D — Partie 1 : Le trafic apparaît ===============================================
 * But       : Faire apparaître une voiture du trafic sur une voie libre, loin du héros, avec un modèle tiré au hasard :
 *             60 % de berlines, 25 % de camionnettes, 15 % de voitures de sport, et une couleur au hasard.
 * Reçoit    : pPartie (modifiée : une case libre du tableau des véhicules). distanceMinHeros : en pixels.
 * Renvoie   : l'indice de la nouvelle voiture, ou -1 si le tableau est plein ou si aucune place n'a été trouvée
 *             en 50 essais.
 * Exemples  : tableau des véhicules plein -> -1
 *             case tirée dans un carrefour, ou à moins de distanceMinHeros du héros, ou à moins de 2,5 cases d'un autre
 *               véhicule -> on fait un autre essai
 *             sinon : véhicule ROLE_TRAFIC au centre de la case, tourné dans le sens de la voie (direction = voie)
 * Pistes    : Fonctions utiles : emplacementVehiculeLibre, voieDeLaCase (partie 2), angleDeDirection, positionHerosX/Y,
 *             initialiserVehicule. Comment obtenir 60 / 25 / 15 % avec un seul tirage ?
 * Tests     : tests/test_trafic.c -> testApparitionSurUneVoie, testPasDeTraficSansPlace, testModelesDuTraficAuHasard
 * Indices   : docs/indices/bloc-D.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
int apparitionVehiculeTrafic(Partie *pPartie, float distanceMinHeros) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) distanceMinHeros;
    return -1;
}

/* ===== Partie 5 : garder ses distances ===== */

/* 1 si un autre véhicule (ou le héros à pied) occupe la case (ligne, colonne). */
int caseOccupee(const Partie *pPartie, int indice, int ligne, int colonne) {
    float x = centreDeCase(colonne);
    float y = centreDeCase(ligne);
    int j;

    for (j = 0; j < NB_MAX_VEHICULES; j++) {
        if (j != indice && pPartie->vehicules[j].actif
            && distanceAuVehicule(&pPartie->vehicules[j], x, y) < TAILLE_CASE / 4.0f) {
            return 1;
        }
    }
    return pPartie->joueur.indiceVehicule < 0 && distance(x, y, pPartie->joueur.x, pPartie->joueur.y) < TAILLE_CASE * 0.7f;
}

/* ===== TODO(etudiant) — Bloc D — Partie 5 : Garder ses distances =============================================
 * But       : obstacleDevant : 1 si une autre voiture active, ou le héros S'IL EST À PIED, est juste devant le véhicule
 *             d'indice donné : à moins de 1,6 case devant lui et à moins de 0,45 case sur le côté.
 *             tropLoinDuHeros : la ville est grande, ce qui vit n'existe qu'autour du héros. 1 si le point (x, y) est à plus de
 *             RAYON_VIE cases du héros (en (herosX, herosY)) : la voiture ou le passant doit disparaître. 0 sinon.
 * Reçoit    : obstacleDevant : la partie (non modifiée) et l'indice du véhicule. tropLoinDuHeros : deux points, en pixels.
 * Renvoie   : 1 ou 0.
 * Exemples  : voiture vers l'est en (1000, 1000), autre voiture en (1080, 1000) -> 1 ; en (920, 1000) (derrière) -> 0
 *             héros en voiture juste devant -> 0 (c'est la collision qui s'en charge)
 *             tropLoinDuHeros à 33 cases en ligne droite -> 1 ; à 25 cases en x ET 25 cases en y (35 cases en diagonale) -> 1
 * Pistes    : Pour « devant » et « sur le côté » : projetez l'écart (dx, dy) sur la direction (cos, sin) du véhicule.
 *             RAYON_VIE est en cases, les positions en pixels : comment comparer ?
 * Tests     : tests/test_trafic.c -> testObstacleDevant, testTropLoinDuHeros, testTropLoinEnDiagonale, testLeTraficRouleCorrectement
 * Indices   : docs/indices/bloc-D.md (partie 5), à ouvrir niveau par niveau
 * ============================================================================================================== */
int obstacleDevant(const Partie *pPartie, int indice) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) indice;
    return 0;
}

/* ===== Code fourni : rouler (utilise les parties 2, 3 et 5) ===== */

void deplacerVehiculeTrafic(Partie *pPartie, int indice) {
    Vehicule *pVehicule = &pPartie->vehicules[indice];
    const Carte *pCarte = &pPartie->carte;
    float cibleX = centreDeCase(pVehicule->colonneCible);
    float cibleY = centreDeCase(pVehicule->ligneCible);
    int ligne, colonne, voie, nouvelleDirection, ligneSuivante, colonneSuivante;
    float angle;

    if (pVehicule->attente > 0) {   /* éclaboussé de peinture : le conducteur s'arrête pour s'essuyer */
        pVehicule->attente--;
        pVehicule->vitesse = 0;
        return;
    }

    if (distance(pVehicule->x, pVehicule->y, cibleX, cibleY) > VITESSE_TRAFIC) {
        /* --- En route vers le centre de la case cible --- */
        if (obstacleDevant(pPartie, indice)) {
            pVehicule->vitesse = 0;
            return;
        }
        angle = angleVers(pVehicule->x, pVehicule->y, cibleX, cibleY);
        pVehicule->x += cosf(angle) * VITESSE_TRAFIC;
        pVehicule->y += sinf(angle) * VITESSE_TRAFIC;
        pVehicule->vitesse = VITESSE_TRAFIC;
        return;
    }

    /* --- Arrivé au centre de la case : on choisit la suivante --- */
    pVehicule->x = cibleX;
    pVehicule->y = cibleY;
    ligne = pVehicule->ligneCible;
    colonne = pVehicule->colonneCible;
    voie = voieDeLaCase(pCarte, ligne, colonne);
    if (voie == VOIE_CARREFOUR) {
        nouvelleDirection = choisirDirectionTrafic(pCarte, ligne, colonne, pVehicule->direction, pVehicule->aTourne);
    } else if (voie != VOIE_AUCUNE) {
        nouvelleDirection = voie;   /* sur une voie, on suit le sens de circulation */
    } else {
        pVehicule->role = ROLE_GAREE;   /* poussée hors de la route : elle s'arrête là */
        pVehicule->vitesse = 0;
        return;
    }
    ligneSuivante = ligne + deltaLigne(nouvelleDirection);
    colonneSuivante = colonne + deltaColonne(nouvelleDirection);

    /* Partie 3 : avant d'entrer dans un carrefour, on respecte le feu. */
    if (doitSArreterAuFeu(pCarte, ligne, colonne, nouvelleDirection, pPartie->nbImages)) {
        pVehicule->vitesse = 0;
        return;
    }
    /* Une voiture est plus longue qu'une case : on vérifie les DEUX cases suivantes.
     * Si elles sont occupées, on attend (au bout de 3 s, on force le passage pour éviter un blocage). */
    if ((caseOccupee(pPartie, indice, ligneSuivante, colonneSuivante)
         || caseOccupee(pPartie, indice, ligneSuivante + deltaLigne(nouvelleDirection), colonneSuivante + deltaColonne(nouvelleDirection)))
        && pVehicule->compteurBloque < 3 * IMAGES_PAR_SECONDE) {
        pVehicule->compteurBloque++;
        pVehicule->vitesse = 0;
        return;
    }
    pVehicule->compteurBloque = 0;
    if (voie == VOIE_CARREFOUR) {
        if (nouvelleDirection != pVehicule->direction) {
            pVehicule->aTourne = 1;   /* un seul virage par carrefour */
        }
    } else {
        pVehicule->aTourne = 0;
    }
    pVehicule->direction = nouvelleDirection;
    pVehicule->angle = angleDeDirection(nouvelleDirection);
    pVehicule->ligneCible = ligneSuivante;
    pVehicule->colonneCible = colonneSuivante;
    pVehicule->vitesse = VITESSE_TRAFIC;
}

void mettreAJourTrafic(Partie *pPartie) {
    int i;
    int nbTrafic = 0, nbGarees = 0;
    Vehicule *pVehicule;

    /* La ville est grande : seules les voitures proches du héros existent. Les autres disparaissent... */
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        pVehicule = &pPartie->vehicules[i];
        if (pVehicule->actif && (pVehicule->role == ROLE_TRAFIC || pVehicule->role == ROLE_GAREE)
            && tropLoinDuHeros(pVehicule->x, pVehicule->y, positionHerosX(pPartie), positionHerosY(pPartie))) {
            pVehicule->actif = 0;
        }
        if (pVehicule->actif && pVehicule->role == ROLE_GAREE) {
            nbGarees++;
        }
    }
    /* ...et d'autres apparaissent autour de lui, hors de l'écran. */
    if (nbGarees < NB_VOITURES_GAREES && pPartie->nbImages % 20 == 10) {
        garerVoitureAuHasard(pPartie, hasardPourcentage(30) ? CASE_PARKING : CASE_TROTTOIR, 14 * TAILLE_CASE);
    }

    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (pPartie->vehicules[i].actif && pPartie->vehicules[i].role == ROLE_TRAFIC) {
            if (pPartie->vehicules[i].degats >= DEGATS_MAX) {
                pPartie->vehicules[i].role = ROLE_GAREE;   /* en panne : le conducteur l'abandonne */
                continue;
            }
            nbTrafic++;
            deplacerVehiculeTrafic(pPartie, i);
        }
    }
    /* On remplace les voitures disparues, « empruntées » ou en panne, de temps en temps et hors de l'écran. */
    if (nbTrafic < NB_VOITURES_TRAFIC && pPartie->nbImages % 20 == 0) {
        apparitionVehiculeTrafic(pPartie, 14 * TAILLE_CASE);
    }
}

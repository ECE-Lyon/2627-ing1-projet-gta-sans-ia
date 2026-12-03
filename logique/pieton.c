/*
 * pieton.c — bloc D, partie 4 : les passants.
 */
#include <math.h>
#include "partie.h"
#include "trafic.h"
#include "outils.h"

int apparitionPieton(Partie *pPartie, float distanceMinHeros) {
    int indice, essai, ligne, colonne;
    float x, y;
    Pieton *pPieton;

    for (indice = 0; indice < NB_MAX_PIETONS && pPartie->pietons[indice].actif; indice++) {
        /* on cherche une case libre du tableau */
    }
    if (indice == NB_MAX_PIETONS) {
        return -1;
    }
    for (essai = 0; essai < 50; essai++) {
        caseAuHasardAutour(pixelVersCase(positionHerosY(pPartie)), pixelVersCase(positionHerosX(pPartie)), RAYON_APPARITION,
                           &ligne, &colonne);
        if (typeDeCase(&pPartie->carte, ligne, colonne) != CASE_TROTTOIR) {
            continue;   /* les passants n'apparaissent que sur les trottoirs */
        }
        x = centreDeCase(colonne) + (float) hasardEntre(-16, 16);
        y = centreDeCase(ligne) + (float) hasardEntre(-16, 16);
        if (distance(x, y, positionHerosX(pPartie), positionHerosY(pPartie)) >= distanceMinHeros) {
            pPieton = &pPartie->pietons[indice];
            pPieton->actif = 1;
            pPieton->x = x;
            pPieton->y = y;
            pPieton->direction = hasardEntre(0, 3);
            pPieton->angleFuite = 0;
            pPieton->etat = PIETON_FLANE;
            pPieton->compteur = hasardEntre(IMAGES_PAR_SECONDE, 3 * IMAGES_PAR_SECONDE);
            pPieton->couleur = hasardEntre(0, NB_COULEURS_PIETON - 1);
            return indice;
        }
    }
    return -1;
}

void ajouterPietonEnFuite(Partie *pPartie, float x, float y) {
    int indice = apparitionPieton(pPartie, 0);

    if (indice < 0) {
        return;   /* plus de place dans le tableau : tant pis, le conducteur s'éclipse */
    }
    pPartie->pietons[indice].x = x;
    pPartie->pietons[indice].y = y;
    pPartie->pietons[indice].etat = PIETON_FUIT;
    pPartie->pietons[indice].compteur = 150;
    pPartie->pietons[indice].angleFuite = (float) hasardEntre(0, 359) * (float) M_PI / 180.0f;
}

/* ===== TODO(etudiant) — Bloc D — Partie 4 : Les passants =====================================================
 * But       : flanerPieton : le passant marche tout droit (direction VOIE_EST...) à VITESSE_FLANE. S'il est sur un
 *             trottoir (ou une cabine), il doit y rester. Quand son compteur est écoulé ou que le chemin est bloqué, il
 *             choisit une nouvelle direction au hasard et un nouveau compteur entre 1 et 3 secondes.
 *             fuirPieton : le passant court à VITESSE_FUITE dans la direction angleFuite ; contre un mur, il tourne d'un
 *             quart de tour (PI / 2). Son compteur diminue ; à 0, il se remet à flâner (PIETON_FLANE, nouveau compteur).
 * Reçoit    : La carte (non modifiée) et le passant (modifié). Demi-côté du passant : DEMI_TAILLE_PIETON.
 * Renvoie   : rien.
 * Exemples  : direction VOIE_EST, trottoir libre devant -> x augmente de VITESSE_FLANE, compteur - 1
 *             la case devant est une route -> il ne bouge pas, nouvelle direction et nouveau compteur
 *             fuite vers un mur -> position inchangée, angleFuite + PI / 2
 * Pistes    : deltaLigne et deltaColonne (trafic.h) donnent le pas d'une direction. typeDeCaseAuPixel, zoneLibre, hasardEntre.
 * Tests     : tests/test_trafic.c -> testLesPassantsRestentSurLesTrottoirs, testUnPassantFuitLaVoitureDuHeros, testFuiteContreUnMur
 * Indices   : docs/indices/bloc-D.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
void flanerPieton(const Carte *pCarte, Pieton *pPieton) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) pPieton;
}

/* TODO(etudiant) — Bloc D — Partie 4 (même spécification que flanerPieton) */
void fuirPieton(const Carte *pCarte, Pieton *pPieton) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) pPieton;
}

void mettreAJourPietons(Partie *pPartie) {
    Vehicule *pVehicule = vehiculeDuHeros(pPartie);
    float herosX = positionHerosX(pPartie);
    float herosY = positionHerosY(pPartie);
    int i;
    int nbPietons = 0;
    float d;
    Pieton *pPieton;

    for (i = 0; i < NB_MAX_PIETONS; i++) {
        pPieton = &pPartie->pietons[i];
        if (!pPieton->actif) {
            continue;
        }
        d = distance(herosX, herosY, pPieton->x, pPieton->y);
        if (tropLoinDuHeros(pPieton->x, pPieton->y, herosX, herosY)) {
            pPieton->actif = 0;   /* trop loin du héros : il disparaît (un autre apparaîtra plus près) */
            continue;
        }
        nbPietons++;

        /* Bousculé par la voiture du héros : il voit des étoiles (dessin animé !), et un témoin appelle la police. */
        if (pVehicule != NULL && fabsf(pVehicule->vitesse) > 3.0f && distanceAuVehicule(pVehicule, pPieton->x, pPieton->y) < 12
            && pPieton->etat != PIETON_ETOURDI) {
            pPieton->etat = PIETON_ETOURDI;
            pPieton->compteur = DUREE_ETOURDI;
            ajouterEtoiles(&pPartie->recherche, 1);
        }
        /* Une voiture fonce vers lui : il s'écarte en courant. */
        else if (pPieton->etat == PIETON_FLANE && pVehicule != NULL && fabsf(pVehicule->vitesse) > 2.0f && d < 3 * TAILLE_CASE) {
            pPieton->etat = PIETON_FUIT;
            pPieton->compteur = 2 * IMAGES_PAR_SECONDE;
            pPieton->angleFuite = angleVers(herosX, herosY, pPieton->x, pPieton->y);
        }

        switch (pPieton->etat) {
            case PIETON_FLANE:
                flanerPieton(&pPartie->carte, pPieton);
                break;
            case PIETON_FUIT:
                fuirPieton(&pPartie->carte, pPieton);
                break;
            case PIETON_ETOURDI:
                pPieton->compteur--;
                if (pPieton->compteur <= 0) {    /* il se relève et file sans demander son reste */
                    pPieton->etat = PIETON_FUIT;
                    pPieton->compteur = (3 * IMAGES_PAR_SECONDE) / 2;
                    pPieton->angleFuite = angleVers(herosX, herosY, pPieton->x, pPieton->y);
                }
                break;
            default:
                break;
        }
    }
    if (nbPietons < NB_PIETONS_VISES && pPartie->nbImages % (IMAGES_PAR_SECONDE / 4) == 0) {
        apparitionPieton(pPartie, 14 * TAILLE_CASE);
    }
}

/*
 * vehicule.c — ÉTAPE 2 (bloc C) : les véhicules.
 */
#include <math.h>
#include "vehicule.h"
#include "outils.h"

/* ===== Partie 4 : les modèles ===== */

ModeleVehicule caracteristiquesModele(int modele) {
    ModeleVehicule m;

    switch (modele) {
        case MODELE_SPORT:
            m.vitesseMax = 12.5f; m.acceleration = 0.26f; m.freinage = 0.45f;
            m.maniabilite = 0.050f; m.longueur = 80; m.largeur = 38;
            break;
        case MODELE_CAMIONNETTE:
            m.vitesseMax = 7.0f;  m.acceleration = 0.11f; m.freinage = 0.28f;
            m.maniabilite = 0.034f; m.longueur = 100; m.largeur = 46;
            break;
        case MODELE_POLICE:
            m.vitesseMax = 11.0f; m.acceleration = 0.22f; m.freinage = 0.40f;
            m.maniabilite = 0.046f; m.longueur = 86; m.largeur = 40;
            break;
        default:   /* MODELE_BERLINE */
            m.vitesseMax = 9.0f;  m.acceleration = 0.15f; m.freinage = 0.36f;
            m.maniabilite = 0.042f; m.longueur = 84; m.largeur = 40;
            break;
    }
    return m;
}

const char *nomModele(int modele) {
    switch (modele) {
        case MODELE_SPORT:       return "voiture de sport";
        case MODELE_CAMIONNETTE: return "camionnette";
        case MODELE_POLICE:      return "voiture de police";
        default:                 return "berline";
    }
}

void initialiserVehicule(Vehicule *pVehicule, int modele, int role, float x, float y, float angle) {
    pVehicule->actif = 1;
    pVehicule->modele = modele;
    pVehicule->role = role;
    pVehicule->x = x;
    pVehicule->y = y;
    pVehicule->angle = angle;
    pVehicule->vitesse = 0;
    pVehicule->degats = 0;
    pVehicule->couleur = 0;
    pVehicule->direction = 0;
    pVehicule->aTourne = 0;
    pVehicule->ligneCible = pixelVersCase(y);
    pVehicule->colonneCible = pixelVersCase(x);
    pVehicule->attente = 0;
    pVehicule->etourdi = 0;
    pVehicule->compteurBloque = 0;
    pVehicule->compteurManoeuvre = 0;
}

/* ===== Partie 1 : prendre le véhicule le plus proche ===== */

/* ===== TODO(etudiant) — Bloc C — Partie 1 : Monter et descendre ==============================================
 * But       : trouverVehiculeLePlusProche : l'indice du véhicule ACTIF le plus proche de (x, y), à distanceMax au plus
 *             (à égalité, le premier trouvé), ou -1.
 *             prendreOuQuitterVehicule (touche E) : à pied, monter dans le véhicule le plus proche (à DISTANCE_MAX_MONTEE au
 *             plus) ; en voiture, descendre si elle est (presque) arrêtée, |vitesse| < 1, et qu'il y a de la place à côté.
 * Reçoit    : vehicules[] et nbVehicules (non modifiés), (x, y) et distanceMax en pixels. pPartie (modifiée).
 * Renvoie   : trouverVehiculeLePlusProche : un indice ou -1. prendreOuQuitterVehicule : rien.
 * Exemples  : véhicules actifs à 30 et 60 pixels, distanceMax 40 -> l'indice du premier ; aucun à moins de 40 -> -1
 *             monter : rôle du véhicule -> ROLE_JOUEUR, joueur.indiceVehicule -> son indice
 *               véhicule du trafic : son conducteur s'enfuit (ajouterPietonEnFuite) et on gagne 1 étoile (ajouterEtoiles) ;
 *               voiture de police : 2 étoiles ; voiture garée : rien de plus
 *             descendre : placerHerosACote doit réussir ; rôle -> ROLE_GAREE, vitesse 0, indiceVehicule -> -1
 * Pistes    : Comment retenir « le meilleur trouvé jusqu'ici » pendant un parcours de tableau ?
 *             Fonctions utiles déjà écrites : vehiculeDuHeros, placerHerosACote (partie.c), afficherMessage.
 * Tests     : tests/test_vehicule.c -> testPlusProcheDansLaDistance, testAucunVehiculeDisponible, testMonterPuisDescendre, testTropLoinPourMonter
 * Indices   : docs/indices/bloc-C.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
int trouverVehiculeLePlusProche(const Vehicule vehicules[], int nbVehicules, float x, float y, float distanceMax) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) vehicules;
    (void) nbVehicules;
    (void) x;
    (void) y;
    (void) distanceMax;
    return -1;
}

/* ===== Partie 4 : collisions d'un véhicule avec le décor ===== */

/* ===== TODO(etudiant) — Bloc C — Partie 4 : La carrosserie dans le décor =====================================
 * But       : positionLibreVehicule : 1 si le véhicule, placé en (x, y) avec cet angle, ne touche que des cases
 *             praticables. Une voiture est longue : on la couvre par DEUX carrés de côté (largeur - 2), l'un vers l'avant,
 *             l'autre vers l'arrière, décalés du centre de (longueur / 2 - demi-côté) le long de l'axe du véhicule.
 *             distanceAuVehicule : la distance entre le point (x, y) et la carrosserie (0 si le point est dessus).
 *             La carrosserie est vue comme un segment (entre les centres des cercles avant et arrière, voir centreCercle)
 *             épaissi de largeur / 2 de chaque côté.
 * Reçoit    : La carte, le véhicule (non modifié : on lit son modèle), une position et un angle (pixels, radians).
 * Renvoie   : positionLibreVehicule : 1 ou 0. distanceAuVehicule : un float >= 0.
 * Exemples  : berline (84 x 40) sur un trottoir, alignée le long -> 1 ; même endroit, nez vers l'immeuble -> 0
 *             point au centre de la voiture -> 0 ; point à 50 pixels devant le centre d'une voiture tournée vers
 *               l'est (le centre du cercle avant est à 22 px) : 50 - 22 - 20 = 8
 * Pistes    : zoneLibre (bloc B) teste un carré. Comment trouver un point situé à d pixels devant le centre, selon l'angle ?
 *             Pour le segment : où est le point du segment le plus proche de (x, y) ? (projection, puis bornerReel)
 * Tests     : tests/test_vehicule.c -> testLeNezDansLeMur, testCollisionAvecUnBatiment, testDistanceALaCarrosserie
 * Indices   : docs/indices/bloc-C.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
int positionLibreVehicule(const Carte *pCarte, const Vehicule *pVehicule, float x, float y, float angle) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) pVehicule;
    (void) x;
    (void) y;
    (void) angle;
    return 1;
}

/* (fonction interne) Centre du cercle avant (sens = 1) ou arrière (sens = -1) du véhicule. */
void centreCercle(const Vehicule *pVehicule, int sens, float *pX, float *pY) {
    ModeleVehicule m = caracteristiquesModele(pVehicule->modele);
    float decalage = (m.longueur - m.largeur) / 2.0f;   /* les cercles touchent l'avant et l'arrière */

    *pX = pVehicule->x + cosf(pVehicule->angle) * decalage * (float) sens;
    *pY = pVehicule->y + sinf(pVehicule->angle) * decalage * (float) sens;
}

/* TODO(etudiant) — Bloc C — Partie 4 (même spécification que positionLibreVehicule) */
float distanceAuVehicule(const Vehicule *pVehicule, float x, float y) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pVehicule;
    (void) x;
    (void) y;
    return 1000.0f;
}

/* ===== Partie 2 : la vitesse ===== */

/* ===== TODO(etudiant) — Bloc C — Partie 2 : Accélérer, freiner, reculer ======================================
 * But       : Mettre à jour la vitesse du véhicule pour une image, selon les commandes :
 *             - accelerer : la vitesse augmente de l'accélération du modèle ;
 *             - sinon freiner : si on avance, la vitesse baisse du freinage du modèle ; si on est arrêté ou qu'on recule,
 *               on recule (la vitesse baisse de 60 % de l'accélération) ;
 *             - sinon : frottement, la vitesse perd FROTTEMENT (une fraction) d'elle-même ; presque nulle (< 0.02) -> 0.
 *             Enfin, la vitesse reste entre -40 % de vitesseMax (marche arrière) et vitesseMax.
 * Reçoit    : pVehicule (modifié : vitesse, en pixels par image ; négative = marche arrière).
 *             accelerer, freiner : 0 ou 1. vitesseMax : la vitesse maximale du moment (0 si le véhicule est en panne).
 * Renvoie   : rien.
 * Exemples  : berline (accélération 0.15) à l'arrêt, accelerer -> vitesse 0.15
 *             vitesse 3, freiner -> 3 - freinage ; vitesse 0, freiner -> -0.09 (on recule)
 *             vitesse 9, vitesseMax 9, accelerer -> reste à 9
 * Pistes    : Les caractéristiques du modèle : ModeleVehicule m = caracteristiquesModele(pVehicule->modele);
 *             Pourquoi borner à la fin plutôt qu'à chaque cas ? Quelle fonction de la boîte à outils borne un float ?
 * Tests     : tests/test_vehicule.c -> testAccelerationLimitee, testFreinagePuisMarcheArriere, testFrottement
 * Indices   : docs/indices/bloc-C.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
void changerVitesseVehicule(Vehicule *pVehicule, int accelerer, int freiner, float vitesseMax) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pVehicule;
    (void) accelerer;
    (void) freiner;
    (void) vitesseMax;
}

/* ===== Partie 3 : la direction ===== */

/* ===== TODO(etudiant) — Bloc C — Partie 3 : Le volant ========================================================
 * But       : Faire tourner le véhicule pour une image. Une voiture ne tourne que si elle roule (|vitesse| > 0.1) ;
 *             en marche arrière, le volant agit à l'envers ; à très basse vitesse, elle tourne moins
 *             (facteur = |vitesse| / 4, limité à 1). L'angle reste entre -PI et PI.
 * Reçoit    : pVehicule (modifié : angle, en radians). tournerGauche, tournerDroite : 0 ou 1.
 * Renvoie   : rien.
 * Exemples  : vitesse 0, droite -> l'angle ne change pas
 *             vitesse 5 (facteur 1), droite, maniabilité 0.042 -> angle + 0.042
 *             vitesse -2 (facteur 0.5), droite -> angle - 0.021 (volant inversé)
 * Pistes    : La maniabilité est dans caracteristiquesModele(pVehicule->modele).maniabilite.
 *             Comment écrire « 1 si on avance, -1 si on recule » ?
 * Tests     : tests/test_vehicule.c -> testNeTournePasALArret, testTourneEnRoulantEtAvanceSelonLAngle, testVolantInverseEnMarcheArriere
 * Indices   : docs/indices/bloc-C.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
void tournerVehicule(Vehicule *pVehicule, int tournerGauche, int tournerDroite) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pVehicule;
    (void) tournerGauche;
    (void) tournerDroite;
}

/* ===== Le pilotage complet (vitesse, direction, déplacement, chocs) ===== */

int piloterVehicule(Vehicule *pVehicule, int accelerer, int freiner, int tournerGauche, int tournerDroite,
                    const Carte *pCarte) {
    float vitesseMax = caracteristiquesModele(pVehicule->modele).vitesseMax;
    float nouveauX, nouveauY, choc;

    if (pVehicule->degats >= DEGATS_MAX) {
        vitesseMax = 0;   /* en panne */
    }
    if (typeDeCaseAuPixel(pCarte, pVehicule->x, pVehicule->y) == CASE_HERBE) {
        vitesseMax = vitesseMax * 0.6f;   /* on roule moins vite dans l'herbe */
    }
    changerVitesseVehicule(pVehicule, accelerer, freiner, vitesseMax);   /* partie 2 */
    tournerVehicule(pVehicule, tournerGauche, tournerDroite);            /* partie 3 */

    /* On avance selon l'angle : cos pour l'axe x, sin pour l'axe y. */
    nouveauX = pVehicule->x + cosf(pVehicule->angle) * pVehicule->vitesse;
    nouveauY = pVehicule->y + sinf(pVehicule->angle) * pVehicule->vitesse;

    /* --- Partie 4 : collision avec le décor --- */
    if (positionLibreVehicule(pCarte, pVehicule, nouveauX, nouveauY, pVehicule->angle)) {
        pVehicule->x = nouveauX;
        pVehicule->y = nouveauY;
        return 0;
    }
    choc = fabsf(pVehicule->vitesse);
    pVehicule->vitesse = -pVehicule->vitesse * 0.3f;   /* rebond */
    if (choc > 5.0f) {
        pVehicule->degats = borner(pVehicule->degats + (int) (choc * 1.5f), 0, DEGATS_MAX);
    }
    return choc > 3.0f;
}

/* ===== Collisions entre véhicules ===== */

int resoudreCollisionVehicules(Vehicule *pA, Vehicule *pB, const Carte *pCarte) {
    float rayonA = caracteristiquesModele(pA->modele).largeur / 2.0f + 2;
    float rayonB = caracteristiquesModele(pB->modele).largeur / 2.0f + 2;
    float ax, ay, bx, by, d, meilleureD = 1e9f, ux = 1, uy = 0, recul, impact;
    int sensA, sensB;

    /* On cherche, parmi les 4 paires de cercles (avant/arrière de A, avant/arrière de B), la plus proche. */
    for (sensA = -1; sensA <= 1; sensA += 2) {
        for (sensB = -1; sensB <= 1; sensB += 2) {
            centreCercle(pA, sensA, &ax, &ay);
            centreCercle(pB, sensB, &bx, &by);
            d = distance(ax, ay, bx, by);
            if (d < meilleureD) {
                meilleureD = d;
                if (d > 0.01f) {
                    ux = (bx - ax) / d;   /* vecteur unitaire de A vers B */
                    uy = (by - ay) / d;
                }
            }
        }
    }
    if (meilleureD >= rayonA + rayonB) {
        return 0;
    }
    recul = (rayonA + rayonB - meilleureD) / 2.0f;
    /* On écarte chacun de la moitié du chevauchement, seulement s'il ne rentre pas dans un mur. */
    if (positionLibreVehicule(pCarte, pA, pA->x - ux * recul, pA->y - uy * recul, pA->angle)) {
        pA->x -= ux * recul;
        pA->y -= uy * recul;
    }
    if (positionLibreVehicule(pCarte, pB, pB->x + ux * recul, pB->y + uy * recul, pB->angle)) {
        pB->x += ux * recul;
        pB->y += uy * recul;
    }

    impact = fabsf(pA->vitesse) + fabsf(pB->vitesse);
    pA->vitesse *= 0.5f;
    pB->vitesse *= 0.5f;
    if (impact > 4.0f) {
        pA->degats = borner(pA->degats + (int) (impact / 2), 0, DEGATS_MAX);
        pB->degats = borner(pB->degats + (int) (impact / 2), 0, DEGATS_MAX);
        return 1;
    }
    return 0;
}

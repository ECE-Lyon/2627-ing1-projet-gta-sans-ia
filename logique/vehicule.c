/*
 * vehicule.c — bloc C : les véhicules.
 */
#include <math.h>
#include "vehicule.h"
#include "outils.h"

/* ===== Partie 4 : les modèles ===== */

/* ===== TODO(etudiant) — Bloc C — Partie 4 : Les modèles et le décor ==========================================
 * But       : caracteristiquesModele : les caractéristiques (ModeleVehicule, voir vehicule.h) de chaque modèle :
 *               MODELE_SPORT       : vitesseMax 12.5, accélération 0.26, freinage 0.45, maniabilité 0.050, 80 x 38 pixels ;
 *               MODELE_CAMIONNETTE : 7.0, 0.11, 0.28, 0.034, 100 x 46 ; MODELE_POLICE : 11.0, 0.22, 0.40, 0.046, 86 x 40 ;
 *               MODELE_BERLINE (et tout autre numéro) : 9.0, 0.15, 0.36, 0.042, 84 x 40.
 *             positionLibreVehicule : 1 si le véhicule, placé en (x, y) avec cet angle, ne touche que des cases
 *             praticables. Une voiture est longue : on la couvre par DEUX carrés de demi-côté (largeur / 2 - 1), l'un vers
 *             l'avant, l'autre vers l'arrière, décalés du centre de (longueur / 2 - demi-côté) le long de l'axe du véhicule.
 * Reçoit    : caracteristiquesModele : un numéro de modèle (MODELE_...). positionLibreVehicule : la carte et le véhicule
 *             (non modifiés : on lit son modèle), une position et un angle (pixels, radians).
 * Renvoie   : caracteristiquesModele : une structure ModeleVehicule remplie. positionLibreVehicule : 1 ou 0.
 * Exemples  : caracteristiquesModele(MODELE_SPORT).vitesseMax -> 12.5 ; caracteristiquesModele(42).longueur -> 84
 *             berline (84 x 40) sur un trottoir, alignée le long -> 1 ; même endroit, nez vers l'immeuble -> 0
 * Pistes    : Une fonction peut-elle renvoyer une structure entière ? Comment remplir ses champs un par un ?
 *             zoneLibre (bloc B) teste un carré. Comment trouver le point situé à d pixels devant le centre, selon l'angle ?
 * Tests     : tests/test_vehicule.c -> testModelesDifferents, testLeNezDansLeMur, testCollisionAvecUnBatiment
 * Indices   : docs/indices/bloc-C.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
ModeleVehicule caracteristiquesModele(int modele) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) modele;
    ModeleVehicule m = { 9.0f, 0.15f, 0.36f, 0.042f, 84, 40 };   /* provisoire : une berline pour tous */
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

/* TODO(etudiant) — Bloc C — Partie 4 (même spécification que caracteristiquesModele) */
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

float distanceAuVehicule(const Vehicule *pVehicule, float x, float y) {
    ModeleVehicule m = caracteristiquesModele(pVehicule->modele);
    float avantX, avantY, arriereX, arriereY, segX, segY, longueur2, t, d;

    centreCercle(pVehicule, 1, &avantX, &avantY);
    centreCercle(pVehicule, -1, &arriereX, &arriereY);
    /* Projection du point sur le segment arrière -> avant (t entre 0 et 1). */
    segX = avantX - arriereX;
    segY = avantY - arriereY;
    longueur2 = segX * segX + segY * segY;
    t = longueur2 > 0 ? ((x - arriereX) * segX + (y - arriereY) * segY) / longueur2 : 0;
    t = bornerReel(t, 0, 1);
    d = distance(x, y, arriereX + t * segX, arriereY + t * segY) - m.largeur / 2.0f;
    return d > 0 ? d : 0;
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
 * Tests     : tests/test_vehicule.c -> testAccelerationLimitee, testFreinagePuisMarcheArriere, testFrottement, testPanne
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

/* ===== Partie 5 : collisions entre véhicules ===== */

/* ===== TODO(etudiant) — Bloc C — Partie 5 : Les chocs entre véhicules ========================================
 * But       : Séparer deux véhicules qui se chevauchent et dire s'il y a eu un vrai choc. Chaque véhicule est vu comme
 *             deux cercles de rayon (largeur / 2 + 2), centrés à l'avant et à l'arrière (centreCercle, sens 1 et -1).
 *             1. Parmi les 4 paires (avant ou arrière de A, avant ou arrière de B), garder la plus proche et le vecteur
 *                unitaire (ux, uy) de A vers B. 2. Si cette distance est >= à la somme des rayons : rien, renvoyer 0.
 *             3. Sinon, écarter A de -recul et B de +recul le long de (ux, uy), recul = moitié du chevauchement, chacun
 *                seulement si sa nouvelle position est libre (positionLibreVehicule). 4. Chacun perd la moitié de sa vitesse.
 *             5. Si |vitesse A| + |vitesse B| (avant le choc) > 4 : chacun prend (impact / 2) de dégâts (bornés entre 0
 *                et DEGATS_MAX), et on renvoie 1. Sinon 0.
 * Reçoit    : pA, pB : les deux véhicules (modifiés : x, y, vitesse, dégâts). pCarte : la carte (non modifiée).
 * Renvoie   : 1 s'il y a eu un vrai choc (assez rapide pour abîmer), 0 sinon.
 * Exemples  : deux berlines l'une derrière l'autre, à 60 pixels, la première à la vitesse 8 -> écartées, abîmées, 1
 *             deux camionnettes côte à côte sur deux voies voisines (64 pixels) -> les cercles ne se touchent pas, 0
 *             on se frôle à la vitesse 1 -> écartées, vitesse 0.5, pas de dégâts, 0
 * Pistes    : Comment parcourir les 4 paires avec deux boucles (sens = -1 puis 1) ?
 *             Un vecteur unitaire, c'est l'écart (dx, dy) divisé par sa longueur : que faire si la longueur vaut 0 ?
 * Tests     : tests/test_vehicule.c -> testCollisionEntreDeuxVehicules, testPasDeChocEntreDeuxVoies, testPetitChocSansDegats
 * Indices   : docs/indices/bloc-C.md (partie 5), à ouvrir niveau par niveau
 * ============================================================================================================== */
int resoudreCollisionVehicules(Vehicule *pA, Vehicule *pB, const Carte *pCarte) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pA;
    (void) pB;
    (void) pCarte;
    return 0;
}

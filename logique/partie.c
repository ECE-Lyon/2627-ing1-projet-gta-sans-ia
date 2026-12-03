/*
 * partie.c — Le chef d'orchestre : initialisation et mise à jour de toute la partie.
 */
#include <stdio.h>
#include <math.h>
#include "partie.h"
#include "outils.h"

/* ---------- Petits outils ---------- */

void afficherMessage(Partie *pPartie, const char *texte) {
    /* snprintf copie le texte sans jamais dépasser la taille du tableau (le '\0' final compris). */
    snprintf(pPartie->message, NB_MAX_CARACTERES_MESSAGE, "%s", texte);
    pPartie->dureeMessage = DUREE_MESSAGE;
}

Vehicule *vehiculeDuHeros(Partie *pPartie) {
    if (pPartie->joueur.indiceVehicule < 0) {
        return NULL;
    }
    return &pPartie->vehicules[pPartie->joueur.indiceVehicule];
}

float positionHerosX(const Partie *pPartie) {
    return pPartie->joueur.x;   /* tenu à jour même en voiture (voir mettreAJourPartie) */
}

float positionHerosY(const Partie *pPartie) {
    return pPartie->joueur.y;
}

int secondesEcoulees(const Partie *pPartie) {
    return pPartie->nbImages / IMAGES_PAR_SECONDE;
}

int emplacementVehiculeLibre(const Partie *pPartie) {
    int i;

    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (!pPartie->vehicules[i].actif) {
            return i;
        }
    }
    return -1;
}

/* ---------- Initialisation ---------- */

int garerVoitureAuHasard(Partie *pPartie, int typeCase, float distanceMinHeros) {
    int indice = emplacementVehiculeLibre(pPartie);
    int ligne, colonne, modele;
    float x, y, angle;
    Vehicule *pVehicule;

    if (indice < 0) {
        return 0;
    }
    caseAuHasardAutour(pixelVersCase(positionHerosY(pPartie)), pixelVersCase(positionHerosX(pPartie)), RAYON_APPARITION,
                       &ligne, &colonne);
    if (typeDeCase(&pPartie->carte, ligne, colonne) != typeCase) {
        return 0;   /* pas le bon type de case : on réessaiera plus tard */
    }
    x = centreDeCase(colonne);
    y = centreDeCase(ligne);
    if (distance(x, y, positionHerosX(pPartie), positionHerosY(pPartie)) < distanceMinHeros
        || trouverVehiculeLePlusProche(pPartie->vehicules, NB_MAX_VEHICULES, x, y, TAILLE_CASE * 2.0f) >= 0) {
        return 0;   /* trop près du héros, ou déjà une voiture juste à côté : on n'insiste pas */
    }
    modele = hasardPourcentage(25) ? MODELE_SPORT : hasardEntre(MODELE_BERLINE, MODELE_CAMIONNETTE);
    pVehicule = &pPartie->vehicules[indice];
    /* Sur un parking : garée « en bataille » (vers le nord). Sur un trottoir : dans le sens du trottoir. */
    if (typeCase == CASE_PARKING) {
        angle = (float) (-M_PI / 2);
    } else {
        angle = typeDeCase(&pPartie->carte, ligne, colonne + 1) == CASE_TROTTOIR ? 0 : (float) (M_PI / 2);
    }
    initialiserVehicule(pVehicule, modele, ROLE_GAREE, x, y, angle);
    if (!positionLibreVehicule(&pPartie->carte, pVehicule, x, y, pVehicule->angle)) {
        pVehicule->actif = 0;   /* ne rentre pas à cet endroit : tant pis */
        return 0;
    }
    pVehicule->couleur = hasardEntre(0, NB_COULEURS_VEHICULE - 1);
    return 1;
}

void initialiserPartie(Partie *pPartie) {
    int i, nbGarees;

    chargerCarte(&pPartie->carte);
    initialiserJoueur(&pPartie->joueur, LIGNE_DEPART, COLONNE_DEPART);

    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        pPartie->vehicules[i].actif = 0;
    }
    for (i = 0; i < NB_MAX_PIETONS; i++) {
        pPartie->pietons[i].actif = 0;
    }
    for (i = 0; i < NB_MAX_PROJECTILES; i++) {
        pPartie->projectiles[i].actif = 0;
    }

    /* Une voiture de sport garée à côté du départ, pour démarrer en beauté. */
    initialiserVehicule(&pPartie->vehicules[0], MODELE_SPORT, ROLE_GAREE,
                        centreDeCase(COLONNE_DEPART + 3), centreDeCase(LIGNE_DEPART), 0);
    pPartie->vehicules[0].couleur = 1;

    nbGarees = 1;   /* la voiture de sport */
    for (i = 0; i < 40 * NB_VOITURES_GAREES && nbGarees < NB_VOITURES_GAREES; i++) {   /* beaucoup d'essais tombent à côté */
        nbGarees = nbGarees + garerVoitureAuHasard(pPartie, i % 3 == 0 ? CASE_PARKING : CASE_TROTTOIR, 3 * TAILLE_CASE);
    }
    for (i = 0; i < NB_VOITURES_TRAFIC; i++) {
        apparitionVehiculeTrafic(pPartie, 8 * TAILLE_CASE);
    }
    for (i = 0; i < NB_PIETONS_VISES; i++) {
        apparitionPieton(pPartie, 3 * TAILLE_CASE);
    }

    initialiserMission(&pPartie->mission, &pPartie->carte, pPartie->joueur.x, pPartie->joueur.y);
    initialiserRecherche(&pPartie->recherche);
    calculerDistancesVersHeros(pPartie);
    calculerDistancesVersRoutes(pPartie);
    pPartie->argent = 0;
    pPartie->chances = CHANCES_DEPART;
    pPartie->multiplicateur = 1;
    pPartie->nbImages = 0;
    pPartie->compteurTir = 0;
    pPartie->etat = PARTIE_EN_COURS;
    pPartie->compteurEtat = 0;
    pPartie->message[0] = '\0';
    pPartie->dureeMessage = 0;
    afficherMessage(pPartie, "Bienvenue à Vice Circuit ! Une cabine sonne…");
    pPartie->cameraX = pPartie->joueur.x;          /* la caméra démarre sur le héros */
    pPartie->cameraY = pPartie->joueur.y;
    pPartie->cameraAngle = pPartie->joueur.angle;
    mettreAJourCamera(&pPartie->cameraX, &pPartie->cameraY, &pPartie->cameraAngle,
                      pPartie->joueur.x, pPartie->joueur.y, pPartie->joueur.angle);
}

/* ---------- Bloc C, partie 1 : prendre ou quitter un véhicule ---------- */

/* (fonction interne) Cherche une place libre à côté du véhicule pour faire descendre le héros.
 * Renvoie 1 si elle en trouve une (et y place le héros). */
int placerHerosACote(Partie *pPartie, const Vehicule *pVehicule) {
    /* On essaie à gauche, à droite, derrière, puis devant le véhicule. */
    float decalages[4] = { (float) (-M_PI / 2), (float) (M_PI / 2), (float) M_PI, 0 };
    ModeleVehicule m = caracteristiquesModele(pVehicule->modele);
    int i;
    float x, y, distanceSortie;

    for (i = 0; i < 4; i++) {
        /* à côté : la demi-largeur du véhicule + le héros ; devant/derrière : la demi-longueur + le héros */
        distanceSortie = (i < 2 ? m.largeur : m.longueur) / 2.0f + TAILLE_HEROS;
        x = pVehicule->x + cosf(pVehicule->angle + decalages[i]) * distanceSortie;
        y = pVehicule->y + sinf(pVehicule->angle + decalages[i]) * distanceSortie;
        if (zoneLibre(&pPartie->carte, x, y, TAILLE_HEROS / 2.0f)) {
            pPartie->joueur.x = x;
            pPartie->joueur.y = y;
            pPartie->joueur.angle = pVehicule->angle;   /* il regarde dans le même sens que la voiture */
            return 1;
        }
    }
    return 0;
}

/* TODO(etudiant) — Bloc C — Partie 1 (même spécification que trouverVehiculeLePlusProche) */
void prendreOuQuitterVehicule(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* ---------- Collisions entre véhicules ---------- */

/* (fonction interne) Sépare les véhicules qui se chevauchent et tire les conséquences des chocs. */
void gererCollisionsVehicules(Partie *pPartie) {
    int i, j;
    Vehicule *pA, *pB;

    if (pPartie->recherche.compteurChocPolice > 0) {
        pPartie->recherche.compteurChocPolice--;
    }
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        for (j = i + 1; j < NB_MAX_VEHICULES; j++) {
            pA = &pPartie->vehicules[i];
            pB = &pPartie->vehicules[j];
            if (!pA->actif || !pB->actif) {
                continue;
            }
            if (!resoudreCollisionVehicules(pA, pB, &pPartie->carte)) {
                continue;
            }
            /* Un choc avec le héros : la mallette souffre, et la police n'aime pas qu'on la percute. */
            if (pA->role == ROLE_JOUEUR || pB->role == ROLE_JOUEUR) {
                penaliserChoc(&pPartie->mission);
                if ((pA->role == ROLE_POLICE || pB->role == ROLE_POLICE) && pPartie->recherche.compteurChocPolice == 0) {
                    ajouterEtoiles(&pPartie->recherche, 1);
                    pPartie->recherche.compteurChocPolice = 2 * IMAGES_PAR_SECONDE;
                }
            }
        }
    }
}

/* ---------- La mise à jour d'une image ---------- */

void mettreAJourPartie(Partie *pPartie, const Entrees *pEntrees) {
    Vehicule *pVehicule;

    pPartie->nbImages++;
    if (pPartie->dureeMessage > 0) {
        pPartie->dureeMessage--;
    }

    switch (pPartie->etat) {
        case PARTIE_TERMINEE:
            return;                         /* plus rien ne bouge */
        case PARTIE_ARRESTATION:
            pPartie->compteurEtat--;
            if (pPartie->compteurEtat <= 0) {
                appliquerArrestation(pPartie);
            }
            return;                         /* le monde est figé pendant l'animation */
        default:
            break;
    }

    /* --- Le héros --- */
    pVehicule = vehiculeDuHeros(pPartie);
    if (pVehicule == NULL) {
        deplacerJoueurAPied(&pPartie->joueur, pEntrees, &pPartie->carte);   /* bloc B */
    } else {
        if (piloterVehicule(pVehicule, pEntrees->haut, pEntrees->bas, pEntrees->gauche, pEntrees->droite,
                            &pPartie->carte)) {                             /* bloc C */
            penaliserChoc(&pPartie->mission);                               /* bloc E */
        }
        pPartie->joueur.x = pVehicule->x;
        pPartie->joueur.y = pVehicule->y;
        pPartie->joueur.angle = pVehicule->angle;
    }
    if (pEntrees->action) {
        prendreOuQuitterVehicule(pPartie);                                  /* bloc C */
    }
    if (pPartie->compteurTir > 0) {
        pPartie->compteurTir--;
    }
    if (pEntrees->tir && pPartie->compteurTir == 0) {
        tirerPeinture(pPartie);                                             /* bonus */
    }

    /* --- Le monde --- */
    mettreAJourTrafic(pPartie);                                             /* bloc D */
    mettreAJourPietons(pPartie);                                            /* bloc D */
    mettreAJourProjectiles(pPartie);                                        /* bonus */
    gererCollisionsVehicules(pPartie);                                      /* bloc C */
    pVehicule = vehiculeDuHeros(pPartie);
    if (pVehicule != NULL) {                    /* les chocs ont pu déplacer la voiture du héros */
        pPartie->joueur.x = pVehicule->x;
        pPartie->joueur.y = pVehicule->y;
    }
    mettreAJourMission(pPartie);                                            /* bloc E */
    mettreAJourPolice(pPartie);                                             /* bloc F */

    mettreAJourCamera(&pPartie->cameraX, &pPartie->cameraY, &pPartie->cameraAngle,
                      pPartie->joueur.x, pPartie->joueur.y, pPartie->joueur.angle);                  /* bloc B */
}

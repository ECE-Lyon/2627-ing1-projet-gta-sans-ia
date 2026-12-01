/*
 * vehicule.h — ÉTAPE 2 (bloc C) : les véhicules.
 * Tous les véhicules du jeu (garés, trafic, celui du héros, police) sont dans le même tableau
 * partie.vehicules ; leur champ « role » dit qui les conduit.
 */
#ifndef VEHICULE_H
#define VEHICULE_H

#include "parametres.h"
#include "carte.h"

/* ---------- Les modèles ---------- */
#define MODELE_BERLINE      0
#define MODELE_SPORT        1
#define MODELE_CAMIONNETTE  2
#define MODELE_POLICE       3

/* ---------- Qui conduit ? ---------- */
#define ROLE_GAREE   0      /* personne : le véhicule est garé (ou abandonné) */
#define ROLE_TRAFIC  1      /* un habitant (étape 2) */
#define ROLE_JOUEUR  2      /* le héros */
#define ROLE_POLICE  3      /* la police (étape 3) */

/* Partie 4 : les caractéristiques d'un modèle */
typedef struct {
    float vitesseMax;       /* pixels par image */
    float acceleration;     /* gain de vitesse par image quand on accélère */
    float freinage;         /* perte de vitesse par image quand on freine */
    float maniabilite;      /* rotation par image (radians) à pleine vitesse */
    float longueur, largeur;/* en pixels */
} ModeleVehicule;

typedef struct {
    int actif;              /* 0 : case libre du tableau */
    int modele;             /* MODELE_... */
    int role;               /* ROLE_... */
    float x, y;             /* centre, en pixels du monde */
    float angle;            /* direction de l'avant, en radians */
    float vitesse;          /* pixels par image ; négative en marche arrière */
    int degats;             /* de 0 à DEGATS_MAX */
    int couleur;            /* de 0 à NB_COULEURS_VEHICULE - 1 */

    /* Étape 2, bloc D : trafic */
    int direction;          /* VOIE_EST, VOIE_SUD... (voir trafic.h) */
    int aTourne;            /* 1 si la voiture a déjà tourné dans le carrefour qu'elle traverse */
    int ligneCible, colonneCible;   /* case vers laquelle la voiture roule */
    int attente;            /* images d'arrêt forcé (éclaboussée de peinture...) */

    /* Étape 3, bloc F : police */
    int etourdi;            /* images restantes pendant lesquelles le conducteur ne voit plus rien */
    int compteurBloque;     /* images passées à accélérer sans avancer */
    int compteurManoeuvre;  /* images restantes de marche arrière pour se dégager */
} Vehicule;

/* Partie 4 : renvoie les caractéristiques du modèle demandé. */
ModeleVehicule caracteristiquesModele(int modele);

/* Nom du modèle, pour les messages (« une voiture de sport »). */
const char *nomModele(int modele);

/* Prépare un véhicule actif, immobile, en bon état. */
void initialiserVehicule(Vehicule *pVehicule, int modele, int role, float x, float y, float angle);

/* Partie 1 : indice du véhicule actif le plus proche du point (x, y) à moins de distanceMax, ou -1. */
int trouverVehiculeLePlusProche(const Vehicule vehicules[], int nbVehicules, float x, float y, float distanceMax);

/* Partie 2 : met à jour la vitesse (pixels par image) selon les commandes : accélération, freinage puis
 * marche arrière (limitée à 40 % de vitesseMax), frottement quand on ne touche à rien. */
void changerVitesseVehicule(Vehicule *pVehicule, int accelerer, int freiner, float vitesseMax);

/* Partie 3 : fait tourner le véhicule (seulement s'il roule ; volant inversé en marche arrière). */
void tournerVehicule(Vehicule *pVehicule, int tournerGauche, int tournerDroite);

/* Fait avancer le véhicule d'une image selon les commandes (0 ou 1) : vitesse, direction, déplacement, chocs.
 * Renvoie 1 si le véhicule a heurté le décor assez fort pour que ça compte comme un choc. */
int piloterVehicule(Vehicule *pVehicule, int accelerer, int freiner, int tournerGauche, int tournerDroite,
                    const Carte *pCarte);

/* Partie 4 : 1 si le véhicule, placé en (x, y) avec cet angle, ne touche que des cases praticables. */
int positionLibreVehicule(const Carte *pCarte, const Vehicule *pVehicule, float x, float y, float angle);

/* Distance entre le point (x, y) et la carrosserie du véhicule (0 si le point est dessus).
 * La carrosserie est vue comme un segment (de l'arrière à l'avant) épaissi de la demi-largeur. */
float distanceAuVehicule(const Vehicule *pVehicule, float x, float y);

/* Sépare deux véhicules qui se chevauchent. Chaque véhicule est représenté par deux cercles
 * (avant et arrière). Renvoie 1 s'il y a eu un choc (au moins l'un roulait vite). */
int resoudreCollisionVehicules(Vehicule *pA, Vehicule *pB, const Carte *pCarte);

#endif

/*
 * mission.h — bloc E : les missions.
 *
 * Une cabine téléphonique sonne. Le héros décroche (il marche sur la cabine) et reçoit une mission :
 *   - MALLETTE : aller chercher une mallette à un point, puis la déposer à un autre ;
 *   - VOITURE  : « emprunter » une voiture du modèle demandé et la livrer chez le receleur.
 * Chaque mission a un chrono ; la récompense baisse à chaque choc (mallette) ou selon les dégâts (voiture).
 */
#ifndef MISSION_H
#define MISSION_H

#include "carte.h"

/* enum : une liste de constantes entières nommées, idéale pour une machine à états.
 * MISSION_AUCUNE vaut 0, MISSION_ALLER_DEPART vaut 1, etc. */
typedef enum {
    MISSION_AUCUNE,         /* pas de mission : une cabine sonne */
    MISSION_ALLER_DEPART,   /* aller chercher la mallette / trouver la voiture demandée */
    MISSION_ALLER_ARRIVEE,  /* livrer */
    MISSION_REUSSIE,        /* affichage du résultat pendant quelques secondes */
    MISSION_ECHOUEE
} EtatMission;

typedef enum {
    MISSION_MALLETTE,
    MISSION_VOITURE
} TypeMission;

typedef struct {
    EtatMission etat;
    TypeMission type;
    int ligneCabine, colonneCabine;     /* la cabine qui sonne */
    int ligneDepart, colonneDepart;     /* où récupérer la mallette */
    int ligneArrivee, colonneArrivee;   /* où livrer */
    int modeleDemande;                  /* mission VOITURE : MODELE_... demandé */
    int recompense;                     /* en $ */
    int imagesRestantes;                /* chrono */
    int compteurResultat;               /* durée d'affichage du résultat */
} Mission;

/* Partie 5 : choisit au hasard la cabine qui sonne : une case CASE_CABINE à moins de 45 cases du héros
 * (en (herosX, herosY), en pixels), différente de la précédente si possible. Modifie ligneCabine et colonneCabine. */
void choisirCabine(Mission *pMission, const Carte *pCarte, float herosX, float herosY);

/* Prépare l'état « aucune mission » : choisit une cabine qui sonne. */
void initialiserMission(Mission *pMission, const Carte *pCarte, float herosX, float herosY);

/* Partie 1 : tire une nouvelle mission au hasard. Le héros est en (joueurX, joueurY). */
void genererMission(Mission *pMission, const Carte *pCarte, float joueurX, float joueurY);

/* Partie 3 : fait avancer le chrono d'une image. Renvoie 1 si le temps vient d'être écoulé. */
int avancerChrono(Mission *pMission);

/* Partie 3 : pénalité d'un choc pendant le transport de la mallette (-10 %, au minimum 10 $ restants). */
void penaliserChoc(Mission *pMission);

/* Partie 3 : récompense finale d'une voiture livrée, selon ses dégâts (de 0 à DEGATS_MAX). */
int recompenseVoiture(int recompense, int degats);

/* Partie 3 : nombre de secondes restantes au chrono (arrondi au-dessus). */
int secondesRestantes(const Mission *pMission);

#endif

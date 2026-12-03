/*
 * partie.h — Toutes les données d'une partie en cours, et les règles qui agissent sur l'ensemble.
 *
 * Chaque règle est rangée par bloc ; le commentaire indique le fichier .c qui la définit.
 * Rappel : la logique n'inclut jamais Allegro.
 */
#ifndef PARTIE_H
#define PARTIE_H

#include <stdlib.h>   /* pour NULL */
#include "parametres.h"
#include "entrees.h"
#include "carte.h"
#include "joueur.h"
#include "vehicule.h"
#include "pieton.h"
#include "mission.h"
#include "police.h"
#include "peinture.h"

typedef enum {
    PARTIE_EN_COURS,
    PARTIE_ARRESTATION,     /* le héros vient d'être arrêté : courte animation */
    PARTIE_TERMINEE         /* plus de chances : fin de partie */
} EtatPartie;

typedef struct {
    Carte carte;
    Joueur joueur;
    Vehicule vehicules[NB_MAX_VEHICULES];   /* garés, trafic, véhicule du héros, police */
    Pieton pietons[NB_MAX_PIETONS];
    Projectile projectiles[NB_MAX_PROJECTILES];
    Mission mission;
    Recherche recherche;
    short distancesHeros[NB_LIGNES][NB_COLONNES];   /* bloc F : nombre de cases à parcourir pour rejoindre le héros (-1 : inaccessible) */
    short distancesRoute[NB_LIGNES][NB_COLONNES];   /* bloc F : nombre de cases à parcourir pour rejoindre la route la plus proche */

    int argent;             /* en $ : c'est le score */
    int chances;            /* « vies » : une de moins à chaque arrestation */
    int multiplicateur;     /* gains multipliés quand on enchaîne les missions réussies */

    float cameraX;          /* point du monde que regarde la caméra (le héros), en pixels */
    float cameraY;
    float cameraAngle;      /* angle de la caméra : la ville tourne pour que cet angle pointe vers le haut de l'écran */
    int nbImages;           /* nombre de mises à jour depuis le début de la partie */
    int compteurTir;        /* images avant de pouvoir tirer à nouveau */

    EtatPartie etat;
    int compteurEtat;       /* durée restante de l'état PARTIE_ARRESTATION */

    char message[NB_MAX_CARACTERES_MESSAGE];   /* message affiché au centre de l'écran */
    int dureeMessage;                          /* images restantes d'affichage (0 = aucun message) */
} Partie;

/* ===== partie.c : le chef d'orchestre ===== */

/* Prépare une nouvelle partie : carte, héros, véhicules garés, trafic, passants, première mission. */
void initialiserPartie(Partie *pPartie);

/* Fait avancer la partie d'UNE image (1/IMAGES_PAR_SECONDE seconde), en fonction des touches appuyées. */
void mettreAJourPartie(Partie *pPartie, const Entrees *pEntrees);

/* Renvoie le nombre de secondes écoulées depuis le début de la partie. */
int secondesEcoulees(const Partie *pPartie);

/* Affiche un message au centre de l'écran pendant DUREE_MESSAGE images. */
void afficherMessage(Partie *pPartie, const char *texte);

/* Position du héros (ou de son véhicule). */
float positionHerosX(const Partie *pPartie);
float positionHerosY(const Partie *pPartie);

/* Véhicule conduit par le héros, ou NULL s'il est à pied. */
Vehicule *vehiculeDuHeros(Partie *pPartie);

/* Bloc C, partie 1 : prendre le véhicule le plus proche (en l'« empruntant » si quelqu'un le conduit),
 * ou en descendre. */
void prendreOuQuitterVehicule(Partie *pPartie);

/* Indice d'une case libre du tableau des véhicules, ou -1. */
int emplacementVehiculeLibre(const Partie *pPartie);

/* Gare une voiture sur une case du type demandé (CASE_PARKING ou CASE_TROTTOIR), tirée au hasard autour du héros
 * mais au moins à distanceMinHeros pixels de lui. Renvoie 1 si une voiture a été garée, 0 sinon. */
int garerVoitureAuHasard(Partie *pPartie, int typeCase, float distanceMinHeros);

/* ===== trafic.c — bloc D ===== */

/* Partie 1 : fait apparaître une voiture du trafic sur une voie libre, loin du héros. Renvoie son indice ou -1. */
int apparitionVehiculeTrafic(Partie *pPartie, float distanceMinHeros);

/* Partie 5 : 1 si un obstacle (une voiture, ou le héros à pied) est juste devant le véhicule d'indice donné,
 * sur sa voie (à moins de 1,6 case devant et 0,45 case sur le côté). */
int obstacleDevant(const Partie *pPartie, int indice);

/* Fait rouler une voiture du trafic d'une image (voies, carrefours, feux, obstacles). */
void deplacerVehiculeTrafic(Partie *pPartie, int indice);

/* Garde NB_VOITURES_TRAFIC voitures en circulation et les fait toutes rouler. */
void mettreAJourTrafic(Partie *pPartie);

/* ===== pieton.c — bloc D, partie 4 ===== */

/* Fait apparaître un passant sur un trottoir, loin du héros. Renvoie son indice ou -1. */
int apparitionPieton(Partie *pPartie, float distanceMinHeros);

/* Fait apparaître un passant en fuite à la position donnée (conducteur éjecté...). */
void ajouterPietonEnFuite(Partie *pPartie, float x, float y);

/* Partie 4 : le passant marche droit devant lui (direction VOIE_...) sans quitter le trottoir ;
 * il change de direction au hasard quand son compteur est écoulé ou que le chemin est bloqué. */
void flanerPieton(const Carte *pCarte, Pieton *pPieton);

/* Partie 4 : le passant court dans la direction angleFuite ; contre un mur, il tourne d'un quart de tour.
 * Quand son compteur est écoulé, il se remet à flâner. */
void fuirPieton(const Carte *pCarte, Pieton *pPieton);

/* Fait vivre tous les passants : flâner, fuir le danger, être bousculé par le héros. */
void mettreAJourPietons(Partie *pPartie);

/* ===== mission.c — bloc E ===== */

/* Partie 2 : la machine à états de la mission (décrocher, récupérer, livrer, réussite, échec). */
void mettreAJourMission(Partie *pPartie);

/* Partie 5 : position de l'objectif actuel (pour la flèche). Renvoie 0 s'il n'y en a pas. */
int objectifMission(const Partie *pPartie, float *pX, float *pY);

/* Partie 4 : texte de la consigne affichée en bas de l'écran. */
void texteConsigne(const Partie *pPartie, char texte[], int tailleTexte);

/* ===== police.c — bloc F ===== */

/* Code fourni : calcule la « carte des distances » : pour chaque case, le nombre de cases à parcourir
 * (par les routes) pour rejoindre le héros. C'est un parcours en largeur : on part de la case du héros,
 * puis on numérote ses voisines 1, leurs voisines 2, etc. */
void calculerDistancesVersHeros(Partie *pPartie);

/* Code fourni : calcule, une fois pour toutes, la carte des distances vers la route la plus proche
 * (pour qu'une voiture de police sortie de la route sache y revenir en contournant les obstacles). */
void calculerDistancesVersRoutes(Partie *pPartie);

/* Partie 3 : la valeur d'une carte des distances en (ligne, colonne) : vers le héros (versLaRoute = 0)
 * ou vers la route la plus proche (versLaRoute = 1). -1 si la case est inaccessible ou hors de la carte. */
int valeurDistance(const Partie *pPartie, int versLaRoute, int ligne, int colonne);

/* Partie 3 : « descend » une carte des distances : nbPas fois, passe à la case voisine (haut, bas, gauche, droite)
 * dont la distance est la plus petite. (*pLigne, *pColonne) : case de départ, modifiée (case d'arrivée). */
void descendreDistances(const Partie *pPartie, int versLaRoute, int nbPas, int *pLigne, int *pColonne);

/* Code fourni (utilise la partie 3) : point vers lequel une voiture de police doit se diriger (en suivant la carte des distances). */
void pointDePassagePolice(const Partie *pPartie, const Vehicule *pVehicule, float *pX, float *pY);

/* 1 si une voiture de police (non aveuglée) est assez proche pour voir le héros. */
int herosVuParLaPolice(const Partie *pPartie);

/* Partie 2 : fait apparaître une voiture de police loin du héros. Renvoie son indice ou -1. */
int apparitionPolice(Partie *pPartie);

/* Code fourni : une voiture de police pourchasse le héros pendant une image. */
void piloterPolice(Partie *pPartie, int indice);

/* Partie 4 : détecte l'arrestation (héros immobilisé près de la police). */
void verifierArrestation(Partie *pPartie);

/* Partie 4 : applique la sanction après l'animation d'arrestation. */
void appliquerArrestation(Partie *pPartie);

/* Bonus : le garage de peinture efface les étoiles contre PRIX_PEINTURE $. */
void verifierGaragePeinture(Partie *pPartie);

/* Tout le bloc F, à chaque image : baisse des étoiles, apparition et poursuite, arrestation, garage. */
void mettreAJourPolice(Partie *pPartie);

/* ===== peinture.c — bloc G ===== */

/* Partie 1 : lance une boule de peinture devant le héros (dans une case libre du tableau des projectiles). */
void tirerPeinture(Partie *pPartie);

/* Partie 2 : fait avancer une boule d'une image ; elle disparaît au bout de sa durée ou contre un mur. */
void deplacerProjectile(Projectile *pBoule, const Carte *pCarte);

/* Partie 3 : si la boule touche un véhicule (sauf celui du héros) ou un passant, elle l'éclabousse et disparaît. */
void toucherCible(Partie *pPartie, Projectile *pBoule);

/* Partie 4 : effet d'une boule sur le véhicule d'indice j (police aveuglée, automobiliste éberlué...). */
void peindreVehicule(Partie *pPartie, int j);

/* Tous les projectiles, à chaque image. */
void mettreAJourProjectiles(Partie *pPartie);

#endif

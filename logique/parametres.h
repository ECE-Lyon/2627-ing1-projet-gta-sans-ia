/*
 * parametres.h — Les constantes générales du jeu.
 * Utilisé à la fois par la logique et par le moteur.
 * Toutes les distances sont en pixels du monde, toutes les vitesses en pixels par image.
 */
#ifndef PARAMETRES_H
#define PARAMETRES_H

/* ---------- Votre univers (voir le README, § 3) ---------- */
#define NOM_DU_JEU     "Vice Circuit"
#define SLOGAN_DU_JEU  "Le courant passe… ou pas."

/* ---------- Fenêtre ---------- */
#define LARGEUR_FENETRE     1280
#define HAUTEUR_FENETRE     720
#define IMAGES_PAR_SECONDE  60      /* la logique est mise à jour 60 fois par seconde */

/* ---------- Carte ---------- */
#define TAILLE_CASE  64             /* côté d'une case, en pixels : une voie de circulation fait une case de large */
#define NB_LIGNES    220            /* hauteur de la carte, en cases (Lyon, du nord au sud ; une case ≈ 30 m) */
#define NB_COLONNES  240            /* largeur de la carte, en cases (Lyon, d'ouest en est) */
#define RAYON_VIE        32         /* en cases : plus loin du héros, voitures et passants disparaissent... */
#define RAYON_APPARITION 24         /* ...et ils réapparaissent à moins de RAYON_APPARITION cases de lui */

#define LARGEUR_MONDE (NB_COLONNES * TAILLE_CASE)
#define HAUTEUR_MONDE (NB_LIGNES * TAILLE_CASE)

/* ---------- Bloc B : le héros à pied ---------- */
#define VITESSE_PIETON      3.2f    /* en marche avant ; la marche arrière est deux fois plus lente */
#define ROTATION_PIETON     0.07f   /* radians par image quand on tourne */
#define TAILLE_HEROS        24      /* côté du carré de collision du héros */
#define LIGNE_DEPART        110     /* case de départ du héros, devant le campus ECE (écrit par assets/carte/generer_carte.py) */
#define COLONNE_DEPART      134
#define IMAGES_PAR_PAS      8       /* l'animation de marche change d'image toutes les 8 images */
#define LISSAGE_CAMERA      0.12f   /* part de l'écart d'angle rattrapée par la caméra à chaque image */

/* ---------- Bloc C : les véhicules ---------- */
#define NB_MAX_VEHICULES        40
#define DISTANCE_MAX_MONTEE     90.0f   /* distance maximale pour prendre un véhicule */
#define FROTTEMENT              0.025f  /* part de la vitesse perdue à chaque image sans accélérer */
#define DEGATS_MAX              100     /* au-delà, le véhicule tombe en panne */
#define NB_COULEURS_VEHICULE    6

/* ---------- Bloc D : la ville vivante ---------- */
#define NB_VOITURES_GAREES      9
#define NB_VOITURES_TRAFIC      16
#define VITESSE_TRAFIC          4.0f
#define NB_MAX_PIETONS          30
#define NB_PIETONS_VISES        26
#define VITESSE_FLANE           1.2f
#define VITESSE_FUITE           3.6f
#define DUREE_CYCLE_FEUX        12      /* secondes : 5 vert + 1 orange pour chaque axe */

/* ---------- Bloc E : les missions ---------- */
#define DISTANCE_ARRIVEE        50.0f   /* distance à laquelle un point de mission est atteint */
#define MULTIPLICATEUR_MAX      4
#define DUREE_RESULTAT_MISSION  (3 * IMAGES_PAR_SECONDE)

/* ---------- Bloc F : recherché ! ---------- */
#define ETOILES_MAX             5
#define NB_MAX_POLICE           4
#define DISTANCE_MAX_POURSUITE  60      /* en cases : au-delà, la police ne calcule plus le chemin vers le héros */
#define DUREE_BAISSE_ETOILE     (8 * IMAGES_PAR_SECONDE)   /* une étoile disparaît après 8 s sans être vu */
#define DISTANCE_VUE_POLICE     800.0f
#define DISTANCE_ARRESTATION    30.0f   /* distance entre le héros et la carrosserie de la voiture de police */
#define DUREE_ARRESTATION       75      /* images passées collé à la police avant d'être arrêté */
#define CHANCES_DEPART          3
#define PRIX_PEINTURE           300     /* prix du garage de peinture, en $ */
#define NB_MEILLEURS_SCORES     5

/* ---------- Bloc G : le pistolet à peinture ---------- */
#define NB_MAX_PROJECTILES      12
#define VITESSE_PROJECTILE      16.0f
#define DUREE_PROJECTILE        45      /* images */
#define CADENCE_TIR             15      /* images entre deux tirs */
#define DUREE_ETOURDI           (3 * IMAGES_PAR_SECONDE)

/* ---------- Divers ---------- */
#define NB_MAX_CARACTERES_MESSAGE 80
#define DUREE_MESSAGE           (5 * IMAGES_PAR_SECONDE / 2)

#endif

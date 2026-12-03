/*
 * affichage.c — Tout ce qui se dessine pendant la partie.
 *
 * LA CAMÉRA TOURNE : ce qui est devant (la direction pPartie->cameraAngle) s'affiche toujours vers le haut
 * de l'écran, c'est la ville qui tourne. On dessine la ville « à plat », en pixels du monde, à travers une
 * TRANSFORMATION Allegro qui, pour chaque point dessiné :
 *   1. le décale pour que la caméra soit à l'origine (0, 0) ;
 *   2. le fait tourner de -(angle de la caméra) - PI/2 : la direction regardée pointe alors vers le haut ;
 *   3. le place à l'écran autour du point ANCRE (un peu sous le centre, pour mieux voir devant).
 * L'affichage à l'écran (HUD : textes, mini-carte), lui, se dessine sans transformation, directement en pixels de l'écran.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "affichage.h"
#include "lieux.h"
#include "outils.h"
#include "trafic.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define ANCRE_X           (LARGEUR_FENETRE / 2.0f)   /* point de l'écran où se trouve la caméra */
#define ANCRE_Y           (HAUTEUR_FENETRE * 0.62f)
#define RAYON_VISIBLE     13                         /* en cases : au-delà, rien n'est visible à l'écran */
#define ECHELLE_MINI      2.5f                       /* pixels de la mini-carte par case */
#define RAYON_MINI        36                         /* la mini-carte montre 2 x 36 cases autour de la caméra */
#define DISTANCE_NOM      9                          /* en cases : on affiche le nom d'un monument proche */
#define HAUTEUR_BANDEAU_HAUT  50                     /* bandeaux de l'affichage à l'écran (HUD), en pixels */
#define HAUTEUR_BANDEAU_BAS   40
#define OMBRE_X           6.0f                       /* décalage des ombres (le soleil est au nord-ouest) */
#define OMBRE_Y           8.0f

/* ======================================================================
 * Outils internes
 * ====================================================================== */

/* Type de la case (ligne, colonne), ou CASE_INCONNUE si elle est hors de la carte. */
static int typeCase(const Carte *pCarte, int ligne, int colonne) {
    if (ligne < 0 || ligne >= NB_LIGNES || colonne < 0 || colonne >= NB_COLONNES) {
        return CASE_INCONNUE;
    }
    return pCarte->cases[ligne][colonne];
}

static int estRouteAffichage(const Carte *pCarte, int ligne, int colonne) {
    return typeCase(pCarte, ligne, colonne) == CASE_ROUTE;
}

/* Les cases « de trottoir » : on y pose une bordure côté route. */
static int estTrottoir(int type) {
    return type == CASE_TROTTOIR || type == CASE_CABINE || type == CASE_GARAGE || type == CASE_RECELEUR;
}

/* Nombre de cases de route alignées avec (ligne, colonne), dans un sens (dl, dc) ET dans l'autre. */
static int longueurRoute(const Carte *pCarte, int ligne, int colonne, int dl, int dc) {
    int n = 1, k;

    for (k = 1; k <= 3 && estRouteAffichage(pCarte, ligne + k * dl, colonne + k * dc); k++) {
        n++;
    }
    for (k = 1; k <= 3 && estRouteAffichage(pCarte, ligne - k * dl, colonne - k * dc); k++) {
        n++;
    }
    return n;
}

/* Un carrefour : de la route sur plus de 2 cases dans les deux directions (les routes font 2 cases de large). */
static int estCarrefour(const Carte *pCarte, int ligne, int colonne) {
    return estRouteAffichage(pCarte, ligne, colonne)
           && longueurRoute(pCarte, ligne, colonne, 1, 0) > 2 && longueurRoute(pCarte, ligne, colonne, 0, 1) > 2;
}

/* Les bâtiments sont découpés en blocs de 4 x 4 cases : chaque bloc reçoit un des toits. */
static int numeroBloc(int ligne, int colonne) {
    return ((ligne + 1) / 4) * 31 + ((colonne + 1) / 4) * 17;
}

/* Dessine une bande (bordure, parapet, ombre) le long d'un bord de la case dont le coin haut-gauche est (x, y).
 * cote : 0 = haut, 1 = droite, 2 = bas, 3 = gauche. La bande est dessinée à l'intérieur de la case. */
static void bandeLeLongDuBord(ALLEGRO_BITMAP *bande, float x, float y, int cote) {
    float demiLargeur = al_get_bitmap_width(bande) / 2.0f;    /* centre de l'image : le point autour duquel elle tourne */
    float demiHauteur = al_get_bitmap_height(bande) / 2.0f;
    float milieu = TAILLE_CASE / 2.0f;

    switch (cote) {
        case 0:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + milieu, y + demiHauteur, 0, 0); break;
        case 1:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + TAILLE_CASE - demiHauteur, y + milieu, (float) (M_PI / 2), 0); break;
        case 2:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + milieu, y + TAILLE_CASE - demiHauteur, (float) M_PI, 0); break;
        default: al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + demiHauteur, y + milieu, (float) (-M_PI / 2), 0); break;
    }
}

/* La transformation « caméra » : des pixels du monde aux pixels de l'écran. */
static void transformationCamera(const Partie *pPartie, ALLEGRO_TRANSFORM *pCamera) {
    al_identity_transform(pCamera);                                               /* transformation « qui ne fait rien » */
    al_translate_transform(pCamera, -pPartie->cameraX, -pPartie->cameraY);         /* 1. la caméra à l'origine */
    al_rotate_transform(pCamera, -pPartie->cameraAngle - (float) (M_PI / 2));      /* 2. ce qui est devant, vers le haut */
    al_translate_transform(pCamera, ANCRE_X, ANCRE_Y);                             /* 3. à sa place à l'écran */
}

static ALLEGRO_COLOR couleurVoiture(int numero) {
    switch (numero % NB_COULEURS_VEHICULE) {
        case 0:  return al_map_rgb(200, 35, 50);     /* rouge */
        case 1:  return al_map_rgb(40, 95, 205);     /* bleu */
        case 2:  return al_map_rgb(240, 240, 245);   /* blanc */
        case 3:  return al_map_rgb(55, 55, 65);      /* noir */
        case 4:  return al_map_rgb(240, 195, 40);    /* jaune */
        default: return al_map_rgb(165, 170, 180);   /* gris argent */
    }
}

static ALLEGRO_COLOR couleurPieton(int couleur) {
    if (couleur == COULEUR_PEINTURE) {
        return al_map_rgb(255, 0, 210);              /* éclaboussé de peinture */
    }
    switch (couleur) {
        case 0:  return al_map_rgb(240, 240, 240);
        case 1:  return al_map_rgb(70, 140, 230);
        case 2:  return al_map_rgb(245, 190, 60);
        case 3:  return al_map_rgb(90, 190, 110);
        case 4:  return al_map_rgb(220, 90, 70);
        default: return al_map_rgb(160, 120, 210);
    }
}

/* Écrit un texte au-dessus d'un point du monde, toujours à l'endroit (non tourné). */
static void texteDansLeMonde(const ALLEGRO_TRANSFORM *pCamera, const ALLEGRO_FONT *police, ALLEGRO_COLOR couleur,
                             float xMonde, float yMonde, const char *texte) {
    float x = xMonde, y = yMonde;

    al_transform_coordinates(pCamera, &x, &y);    /* position de ce point à l'écran */
    al_draw_text(police, couleur, x, y - 46, ALLEGRO_ALIGN_CENTRE, texte);
}

/* ======================================================================
 * La ville (en pixels du monde : la transformation de la caméra est active)
 * ====================================================================== */

/* Première passe : le sol de la case dont le coin haut-gauche est (x, y). */
static void dessinerSol(const Sprites *pS, const Carte *pCarte, int l, int c, float x, float y) {
    switch (typeCase(pCarte, l, c)) {
        case CASE_ROUTE:    al_draw_bitmap(pS->route, x, y, 0); break;      /* dessine l'image, coin haut-gauche en (x, y) */
        case CASE_PARKING:  al_draw_bitmap(pS->parking, x, y, 0); break;
        case CASE_HERBE:
        case CASE_ARBRE:    al_draw_bitmap(pS->herbe, x, y, 0); break;      /* l'arbre sera posé par-dessus */
        case CASE_EAU:      al_draw_bitmap(pS->eau, x, y, 0); break;
        case CASE_PLACE:    al_draw_bitmap(pS->place, x, y, 0); break;
        case CASE_RAIL:     al_draw_bitmap(pS->rail, x, y, 0); break;
        case CASE_TROTTOIR:
        case CASE_CABINE:
        case CASE_GARAGE:
        case CASE_RECELEUR: al_draw_bitmap(pS->trottoir, x, y, 0); break;   /* cabine et garages : posés par-dessus */
        case CASE_BATIMENT:
            /* Un toit fait 4 x 4 cases : on n'en dessine que le morceau de 64 x 64 qui correspond à cette case. */
            al_draw_bitmap_region(pS->toits[numeroBloc(l, c) % NB_TOITS], ((c + 1) % 4) * TAILLE_CASE,
                                  ((l + 1) % 4) * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE, x, y, 0);
            break;
        default:   /* CASE_INCONNUE : une erreur dans le plan, en rose bien visible */
            al_draw_filled_rectangle(x, y, x + TAILLE_CASE, y + TAILLE_CASE, al_map_rgb(255, 0, 255));
            break;
    }
}

/* Deuxième passe : ce qui se pose sur le sol (marquages, parapets des ponts, bordures, ombres, cabines). */
static void dessinerDecor(const Sprites *pS, const Carte *pCarte, int l, int c, float x, float y) {
    int type = typeCase(pCarte, l, c);
    int dl[4] = { -1, 0, 1, 0 };   /* voisins : haut, droite, bas, gauche */
    int dc[4] = { 0, 1, 0, -1 };
    int cote, horizontale;

    if (type == CASE_ROUTE) {
        for (cote = 0; cote < 4; cote++) {   /* un pont : un parapet le long de l'eau */
            if (typeCase(pCarte, l + dl[cote], c + dc[cote]) == CASE_EAU) {
                bandeLeLongDuBord(pS->bordure, x, y, cote);
            }
        }
        if (estCarrefour(pCarte, l, c)) {
            return;
        }
        /* Passage piéton sur les cases qui touchent un carrefour. Ses bandes sont parallèles à la route. */
        horizontale = longueurRoute(pCarte, l, c, 0, 1) > 2;
        if ((horizontale && (estCarrefour(pCarte, l, c - 1) || estCarrefour(pCarte, l, c + 1)))
            || (!horizontale && (estCarrefour(pCarte, l - 1, c) || estCarrefour(pCarte, l + 1, c)))) {
            al_draw_rotated_bitmap(pS->passage, TAILLE_CASE / 2.0f, TAILLE_CASE / 2.0f, x + TAILLE_CASE / 2.0f,
                                   y + TAILLE_CASE / 2.0f, horizontale ? 0 : (float) (M_PI / 2), 0);
            return;
        }
        /* Ligne discontinue au milieu des routes de 2 cases (dessinée sur le bord commun des deux voies) */
        if (horizontale && estRouteAffichage(pCarte, l + 1, c) && !estRouteAffichage(pCarte, l - 1, c)) {
            al_draw_rotated_bitmap(pS->tirets, TAILLE_CASE / 2.0f, 4, x + TAILLE_CASE / 2.0f, y + TAILLE_CASE, 0, 0);
        }
        if (!horizontale && estRouteAffichage(pCarte, l, c + 1) && !estRouteAffichage(pCarte, l, c - 1)) {
            al_draw_rotated_bitmap(pS->tirets, TAILLE_CASE / 2.0f, 4, x + TAILLE_CASE, y + TAILLE_CASE / 2.0f, (float) (M_PI / 2), 0);
        }
        return;
    }
    if (type == CASE_BATIMENT || type == CASE_EAU || type == CASE_RAIL) {
        return;
    }
    for (cote = 0; cote < 4; cote++) {
        /* Bordure de trottoir côté route */
        if (estTrottoir(type) && estRouteAffichage(pCarte, l + dl[cote], c + dc[cote])) {
            bandeLeLongDuBord(pS->bordure, x, y, cote);
        }
        /* Ombre d'un bâtiment voisin, au nord ou à l'ouest (le soleil est au nord-ouest) */
        if ((cote == 0 || cote == 3) && typeCase(pCarte, l + dl[cote], c + dc[cote]) == CASE_BATIMENT) {
            bandeLeLongDuBord(pS->ombreBord, x, y, cote);
        }
    }
    switch (type) {
        case CASE_CABINE:   al_draw_bitmap(pS->cabine, x, y, 0); break;
        case CASE_GARAGE:   al_draw_bitmap(pS->garage, x, y, 0); break;
        case CASE_RECELEUR: al_draw_bitmap(pS->receleur, x, y, 0); break;
        default:            break;
    }
}

/* On ne dessine que les cases proches de la caméra (pas les 52 800 cases de Lyon à chaque image). */
/* Un feu au bout de chaque voie qui débouche sur un carrefour. */
static void dessinerFeu(const Partie *pPartie, int l, int c, float x, float y) {
    int voie = voieDeLaCase(&pPartie->carte, l, c);
    int couleur;
    float fx, fy, coteX, coteY;
    ALLEGRO_COLOR teinte;

    if (voie < VOIE_EST || voie > VOIE_NORD
        || voieDeLaCase(&pPartie->carte, l + deltaLigne(voie), c + deltaColonne(voie)) != VOIE_CARREFOUR) {
        return;
    }
    couleur = couleurFeu(pPartie->nbImages, voie == VOIE_EST || voie == VOIE_OUEST);
    teinte = couleur == FEU_VERT ? al_map_rgb(60, 255, 120) : (couleur == FEU_ORANGE ? al_map_rgb(255, 170, 0) : al_map_rgb(255, 40, 60));
    /* Sur le trottoir, à droite de la voie, juste avant le carrefour */
    coteX = (float) -deltaLigne(voie);
    coteY = (float) deltaColonne(voie);
    fx = x + TAILLE_CASE / 2.0f + deltaColonne(voie) * 26 + coteX * 40;
    fy = y + TAILLE_CASE / 2.0f + deltaLigne(voie) * 26 + coteY * 40;
    al_draw_filled_rounded_rectangle(fx - 7, fy - 7, fx + 7, fy + 7, 3, 3, al_map_rgb(20, 20, 26));   /* boîtier */
    al_draw_filled_circle(fx, fy, 5, teinte);                                                          /* lampe */
}

static void dessinerVille(const Sprites *pS, const Partie *pPartie) {
    int ligneCamera = (int) floorf(pPartie->cameraY / TAILLE_CASE);
    int colonneCamera = (int) floorf(pPartie->cameraX / TAILLE_CASE);
    int ligneDebut = ligneCamera - RAYON_VISIBLE, ligneFin = ligneCamera + RAYON_VISIBLE;
    int colonneDebut = colonneCamera - RAYON_VISIBLE, colonneFin = colonneCamera + RAYON_VISIBLE;
    int l, c, i;
    const Monument *pM;

    if (ligneDebut < 0) ligneDebut = 0;
    if (colonneDebut < 0) colonneDebut = 0;
    if (ligneFin > NB_LIGNES - 1) ligneFin = NB_LIGNES - 1;
    if (colonneFin > NB_COLONNES - 1) colonneFin = NB_COLONNES - 1;

    al_hold_bitmap_drawing(true);   /* regroupe les dessins d'images : beaucoup plus rapide pour des centaines de cases */
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerSol(pS, &pPartie->carte, l, c, (float) (c * TAILLE_CASE), (float) (l * TAILLE_CASE));
        }
    }
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerDecor(pS, &pPartie->carte, l, c, (float) (c * TAILLE_CASE), (float) (l * TAILLE_CASE));
        }
    }
    for (i = 0; i < NB_MONUMENTS; i++) {   /* les monuments, posés sur leurs cases de bâtiment */
        pM = monument(i);
        if (pM->ligne + pM->hauteur >= ligneDebut && pM->ligne <= ligneFin
            && pM->colonne + pM->largeur >= colonneDebut && pM->colonne <= colonneFin) {
            al_draw_bitmap(pS->monuments[i], (float) (pM->colonne * TAILLE_CASE), (float) (pM->ligne * TAILLE_CASE), 0);
        }
    }
    for (l = ligneDebut; l <= ligneFin; l++) {   /* les arbres (128 x 128) débordent sur les voisines : en dernier */
        for (c = colonneDebut; c <= colonneFin; c++) {
            if (typeCase(&pPartie->carte, l, c) == CASE_ARBRE) {
                al_draw_bitmap(pS->arbre, c * TAILLE_CASE + TAILLE_CASE / 2.0f - 64, l * TAILLE_CASE + TAILLE_CASE / 2.0f - 64, 0);
            }
        }
    }
    al_hold_bitmap_drawing(false);
    for (l = ligneDebut; l <= ligneFin; l++) {   /* les feux tricolores, aux carrefours */
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerFeu(pPartie, l, c, (float) (c * TAILLE_CASE), (float) (l * TAILLE_CASE));
        }
    }
}

/* Le nom des monuments proches, écrit à l'endroit (sans rotation) au-dessus de chacun. */
static void dessinerNomsDesMonuments(Jeu *pJeu, const ALLEGRO_TRANSFORM *pCamera) {
    const Partie *pPartie = pJeu->partie;
    float x, y;
    int i;
    const Monument *pM;

    for (i = 0; i < NB_MONUMENTS; i++) {
        pM = monument(i);
        x = (pM->colonne + pM->largeur / 2.0f) * TAILLE_CASE;   /* le centre du monument, en pixels du monde */
        y = (pM->ligne + pM->hauteur / 2.0f) * TAILLE_CASE;
        if (fabsf(x - pPartie->cameraX) < DISTANCE_NOM * TAILLE_CASE && fabsf(y - pPartie->cameraY) < DISTANCE_NOM * TAILLE_CASE) {
            al_transform_coordinates(pCamera, &x, &y);              /* position de ce point à l'écran */
            al_draw_text(pJeu->policeTexte, al_map_rgb(0, 0, 0), x + 2, y + 2, ALLEGRO_ALIGN_CENTRE, pM->nom);   /* ombre */
            al_draw_text(pJeu->policeTexte, al_map_rgb(255, 245, 210), x, y, ALLEGRO_ALIGN_CENTRE, pM->nom);
        }
    }
}

/* ======================================================================
 * Véhicules et personnages (en pixels du monde : la transformation de la caméra est active)
 * ====================================================================== */

static void dessinerVehicule(const Sprites *pS, const Vehicule *pV, int nbImages) {
    int modele = borner(pV->modele, 0, NB_MODELES_SPRITES - 1);
    ALLEGRO_BITMAP *carrosserie = pS->voitureTeinte[modele];
    float cx = al_get_bitmap_width(carrosserie) / 2.0f;    /* centre de l'image : c'est le point qui tourne */
    float cy = al_get_bitmap_height(carrosserie) / 2.0f;
    ALLEGRO_COLOR teinte = pV->modele == MODELE_POLICE ? al_map_rgb(255, 255, 255) : couleurVoiture(pV->couleur);
    float ox = al_get_bitmap_width(pS->voitureOmbre[modele]) / 2.0f;
    float oy = al_get_bitmap_height(pS->voitureOmbre[modele]) / 2.0f;
    int k;

    al_draw_rotated_bitmap(pS->voitureOmbre[modele], ox, oy, pV->x + OMBRE_X, pV->y + OMBRE_Y, pV->angle, 0);     /* ombre */
    al_draw_tinted_rotated_bitmap(carrosserie, teinte, cx, cy, pV->x, pV->y, pV->angle, 0);                       /* carrosserie colorée */
    al_draw_rotated_bitmap(pS->voitureDetails[modele], cx, cy, pV->x, pV->y, pV->angle, 0);                      /* vitres, phares... */
    if (pV->modele == MODELE_POLICE && pV->role == ROLE_POLICE) {
        al_draw_rotated_bitmap(pS->gyrophare[(nbImages / 8) % 2], cx, cy, pV->x, pV->y, pV->angle, 0);           /* gyrophare */
    }
    if (pV->etourdi > 0 || pV->attente > 0) {                                                                    /* pare-brise peint */
        al_draw_rotated_bitmap(pS->tachePeinture, 14, 14, pV->x + cosf(pV->angle) * 18, pV->y + sinf(pV->angle) * 18, pV->angle, 0);
    }
    if (pV->degats >= 60) {                                                                                      /* il fume */
        for (k = 0; k < 3; k++) {
            float recul = cx + 4 + k * 10;
            float monte = (float) ((nbImages + k * 9) % 30) / 2;
            al_draw_bitmap(pS->fumee, pV->x - cosf(pV->angle) * recul - 16 + monte, pV->y - sinf(pV->angle) * recul - 16 - monte, 0);
        }
    }
}

static void dessinerPieton(const Sprites *pS, const Pieton *pPieton, int numero, int nbImages) {
    float angle = pPieton->etat == PIETON_FLANE ? angleDeDirection(pPieton->direction) : pPieton->angleFuite;
    int image = pPieton->etat == PIETON_ETOURDI ? 0 : ((nbImages / (pPieton->etat == PIETON_FUIT ? 5 : 9) + numero) % NB_IMAGES_MARCHE);
    int k;
    float a;

    al_draw_bitmap(pS->ombrePersonnage, pPieton->x - 18 + 3, pPieton->y - 18 + 4, 0);
    al_draw_tinted_rotated_bitmap(pS->pietonTeinte[image], couleurPieton(pPieton->couleur), 20, 20, pPieton->x, pPieton->y, angle, 0);
    al_draw_rotated_bitmap(pS->pietonTete, 20, 20, pPieton->x, pPieton->y, angle, 0);
    if (pPieton->etat == PIETON_ETOURDI) {   /* il voit des étoiles (dessin animé : personne n'est blessé) */
        for (k = 0; k < 3; k++) {
            a = nbImages * 0.15f + k * 2.09f;
            al_draw_bitmap(pS->etoile, pPieton->x + cosf(a) * 16 - 8, pPieton->y + sinf(a) * 16 - 8, 0);
        }
    }
}

static void dessinerHerosAPied(const Sprites *pS, const Joueur *pJoueur) {
    al_draw_bitmap(pS->ombrePersonnage, pJoueur->x - 18 + 3, pJoueur->y - 18 + 4, 0);
    al_draw_rotated_bitmap(pS->heros[pJoueur->imageAnimation % NB_IMAGES_MARCHE], 20, 20, pJoueur->x, pJoueur->y, pJoueur->angle, 0);
}

/* ======================================================================
 * Objectifs de mission
 * ====================================================================== */

static void dessinerAnneauPulsant(float x, float y, int nbImages, ALLEGRO_COLOR couleur) {
    float r = 34 + 8 * sinf(nbImages * 0.15f);
    al_draw_circle(x, y, r, couleur, 5);
}

static void dessinerObjectifs(const Partie *pPartie) {
    const Mission *pMission = &pPartie->mission;
    float x, y;

    switch (pMission->etat) {
        case MISSION_AUCUNE:
            dessinerAnneauPulsant(centreDeCase(pMission->colonneCabine), centreDeCase(pMission->ligneCabine),
                                  pPartie->nbImages, al_map_rgb(255, 230, 60));
            break;
        case MISSION_ALLER_DEPART:
            if (pMission->type == MISSION_MALLETTE) {
                x = centreDeCase(pMission->colonneDepart);
                y = centreDeCase(pMission->ligneDepart);
                al_draw_filled_rounded_rectangle(x - 14, y - 9, x + 14, y + 11, 3, 3, al_map_rgb(120, 75, 35));   /* mallette */
                al_draw_rounded_rectangle(x - 6, y - 15, x + 6, y - 9, 2, 2, al_map_rgb(120, 75, 35), 3);           /* poignée */
                dessinerAnneauPulsant(x, y, pPartie->nbImages, al_map_rgb(255, 230, 60));
            } else if (objectifMission(pPartie, &x, &y)) {
                dessinerAnneauPulsant(x, y, pPartie->nbImages, al_map_rgb(255, 230, 60));
            }
            break;
        case MISSION_ALLER_ARRIVEE:
            dessinerAnneauPulsant(centreDeCase(pMission->colonneArrivee), centreDeCase(pMission->ligneArrivee),
                                  pPartie->nbImages, al_map_rgb(60, 235, 150));
            break;
        default:
            break;
    }
}

/* La flèche jaune autour du héros, qui montre la direction de l'objectif (dessinée dans le monde). */
static void dessinerFleche(const Partie *pPartie, const ALLEGRO_TRANSFORM *pCamera) {
    float cibleX, cibleY, angle;
    ALLEGRO_TRANSFORM transformation;

    if (!objectifMission(pPartie, &cibleX, &cibleY) || distance(pPartie->joueur.x, pPartie->joueur.y, cibleX, cibleY) < 120) {
        return;
    }
    angle = angleVers(pPartie->joueur.x, pPartie->joueur.y, cibleX, cibleY);
    al_identity_transform(&transformation);
    al_translate_transform(&transformation, 80, 0);                          /* à 80 pixels du héros... */
    al_rotate_transform(&transformation, angle);                             /* ...dans la direction de l'objectif... */
    al_translate_transform(&transformation, pPartie->joueur.x, pPartie->joueur.y);
    al_compose_transform(&transformation, pCamera);                          /* ...puis vue par la caméra */
    al_use_transform(&transformation);
    al_draw_filled_triangle(22, 0, -10, -14, -10, 14, al_map_rgb(255, 230, 60));
    al_draw_triangle(22, 0, -10, -14, -10, 14, al_map_rgb(40, 30, 0), 3);
    al_use_transform(pCamera);
}

static void dessinerEtoile(float cx, float cy, float rayon, ALLEGRO_COLOR couleur) {
    float px[10], py[10], r, angle;
    int k;

    for (k = 0; k < 10; k++) {
        r = (k % 2 == 0) ? rayon : rayon * 0.45f;           /* une pointe, un creux, une pointe... */
        angle = (float) (-M_PI / 2 + k * M_PI / 5);
        px[k] = cx + cosf(angle) * r;
        py[k] = cy + sinf(angle) * r;
    }
    for (k = 0; k < 10; k++) {
        al_draw_filled_triangle(cx, cy, px[k], py[k], px[(k + 1) % 10], py[(k + 1) % 10], couleur);
    }
}

/* ======================================================================
 * Mini-carte et HUD (en pixels de l'écran, sans transformation)
 * ====================================================================== */

/* Un petit triangle qui montre la position et la direction de la caméra sur une carte. */
static void dessinerMarqueur(float x, float y, float angle, float taille) {
    al_draw_filled_triangle(x + cosf(angle) * taille, y + sinf(angle) * taille,
                            x + cosf(angle + 2.5f) * taille * 0.7f, y + sinf(angle + 2.5f) * taille * 0.7f,
                            x + cosf(angle - 2.5f) * taille * 0.7f, y + sinf(angle - 2.5f) * taille * 0.7f,
                            al_map_rgb(255, 255, 255));
}

/* Un point sur la mini-carte, s'il est dans son carré (xMonde, yMonde : en pixels du monde). */
static void pointSurMiniCarte(const Partie *pPartie, float x0, float y0, float cote, float xMonde, float yMonde,
                              float rayon, ALLEGRO_COLOR couleur) {
    float px = x0 + cote / 2 + (xMonde - pPartie->cameraX) / TAILLE_CASE * ECHELLE_MINI;
    float py = y0 + cote / 2 + (yMonde - pPartie->cameraY) / TAILLE_CASE * ECHELLE_MINI;

    if (px > x0 && px < x0 + cote && py > y0 && py < y0 + cote) {
        al_draw_filled_circle(px, py, rayon, couleur);
    }
}

/* La mini-carte, en bas à droite : un morceau du plan autour du héros, toujours orienté au nord.
 * On y voit aussi la police (points clignotants) et l'objectif de la mission (point jaune). */
static void dessinerMiniCarte(Jeu *pJeu) {
    const Partie *pPartie = pJeu->partie;
    float cote = 2 * RAYON_MINI * ECHELLE_MINI;                  /* côté de la mini-carte à l'écran */
    float x0 = LARGEUR_FENETRE - cote - 14, y0 = HAUTEUR_FENETRE - HAUTEUR_BANDEAU_BAS - cote - 10;
    float colonne = pPartie->cameraX / TAILLE_CASE, ligne = pPartie->cameraY / TAILLE_CASE;
    float x, y;
    int i;

    al_draw_filled_rectangle(x0 - 4, y0 - 4, x0 + cote + 4, y0 + cote + 4, al_map_rgba(0, 0, 0, 190));
    al_set_clipping_rectangle((int) x0, (int) y0, (int) cote, (int) cote);   /* on ne dessine que dans ce carré */
    al_draw_scaled_bitmap(pJeu->miniCarte, 0, 0, NB_COLONNES, NB_LIGNES,     /* tout le plan (1 pixel par case)... */
                          x0 + cote / 2 - colonne * ECHELLE_MINI, y0 + cote / 2 - ligne * ECHELLE_MINI,
                          NB_COLONNES * ECHELLE_MINI, NB_LIGNES * ECHELLE_MINI, 0);   /* ...agrandi et centré sur la caméra */
    al_reset_clipping_rectangle();                                            /* on peut de nouveau dessiner partout */
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (pPartie->vehicules[i].actif && pPartie->vehicules[i].role == ROLE_POLICE) {
            pointSurMiniCarte(pPartie, x0, y0, cote, pPartie->vehicules[i].x, pPartie->vehicules[i].y, 3,
                              (pPartie->nbImages / 8) % 2 ? al_map_rgb(255, 40, 60) : al_map_rgb(40, 90, 255));
        }
    }
    if (objectifMission(pPartie, &x, &y)) {
        pointSurMiniCarte(pPartie, x0, y0, cote, x, y, 3.5f, al_map_rgb(255, 230, 60));
    }
    dessinerMarqueur(x0 + cote / 2, y0 + cote / 2, pPartie->cameraAngle, 8);
    al_draw_text(pJeu->policePetite, al_map_rgb(255, 255, 255), x0 + 4, y0, ALLEGRO_ALIGN_LEFT, "N");
}

static void dessinerHud(Jeu *pJeu) {
    const Partie *pPartie = pJeu->partie;
    char texte[NB_MAX_CARACTERES_MESSAGE];
    float centreX = LARGEUR_FENETRE / 2.0f;
    int i, largeur;
    int ligne = (int) floorf(pPartie->cameraY / TAILLE_CASE), colonne = (int) floorf(pPartie->cameraX / TAILLE_CASE);
    ALLEGRO_COLOR couleurEtoile;

    /* --- Bandeau du haut : argent, étoiles, chances --- */
    al_draw_filled_rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_BANDEAU_HAUT, al_map_rgba(0, 0, 0, 170));
    al_draw_textf(pJeu->policeMoyenne, al_map_rgb(80, 255, 140), 16, 0, ALLEGRO_ALIGN_LEFT, "%d $", pPartie->argent);
    if (pPartie->multiplicateur > 1) {
        largeur = al_get_text_width(pJeu->policeMoyenne, "0000000 $");
        al_draw_textf(pJeu->policeTexte, al_map_rgb(255, 230, 60), 16 + largeur, 10, ALLEGRO_ALIGN_LEFT, "x%d", pPartie->multiplicateur);
    }
    for (i = 0; i < ETOILES_MAX; i++) {
        /* Les étoiles clignotent quand la police a perdu la trace du héros (elles vont bientôt baisser). */
        if (i < pPartie->recherche.etoiles) {
            couleurEtoile = (pPartie->recherche.compteurBaisse > 0 && (pPartie->nbImages / 12) % 2)
                            ? al_map_rgb(150, 120, 30) : al_map_rgb(255, 210, 40);
        } else {
            couleurEtoile = al_map_rgb(60, 55, 75);
        }
        dessinerEtoile(centreX + (i - 2) * 36, HAUTEUR_BANDEAU_HAUT / 2.0f, 14, couleurEtoile);
    }
    for (i = 0; i < pPartie->chances; i++) {   /* une petite voiture par chance restante */
        al_draw_filled_rounded_rectangle(LARGEUR_FENETRE - 40 - i * 34, 16, LARGEUR_FENETRE - 14 - i * 34, 32, 3, 3,
                                         al_map_rgb(255, 60, 170));
    }

    /* --- Bandeau du bas : consigne et chrono --- */
    al_draw_filled_rectangle(0, HAUTEUR_FENETRE - HAUTEUR_BANDEAU_BAS, LARGEUR_FENETRE, HAUTEUR_FENETRE, al_map_rgba(0, 0, 0, 170));
    texteConsigne(pPartie, texte, NB_MAX_CARACTERES_MESSAGE);
    al_draw_text(pJeu->policeTexte, al_map_rgb(255, 255, 255), 16, HAUTEUR_FENETRE - HAUTEUR_BANDEAU_BAS + 2, ALLEGRO_ALIGN_LEFT, texte);
    if (pPartie->mission.etat == MISSION_ALLER_DEPART || pPartie->mission.etat == MISSION_ALLER_ARRIVEE) {
        i = secondesRestantes(&pPartie->mission);
        al_draw_textf(pJeu->policeTexte, i <= 10 ? al_map_rgb(255, 60, 80) : al_map_rgb(255, 230, 60),
                      LARGEUR_FENETRE - 16, HAUTEUR_FENETRE - HAUTEUR_BANDEAU_BAS + 2, ALLEGRO_ALIGN_RIGHT, "%d:%02d", i / 60, i % 60);
    }

    /* --- Le quartier où l'on se trouve, sous le bandeau --- */
    al_draw_text(pJeu->policePetite, al_map_rgb(0, 0, 0), centreX + 1, HAUTEUR_BANDEAU_HAUT + 5, ALLEGRO_ALIGN_CENTRE, nomDuQuartier(ligne, colonne));
    al_draw_text(pJeu->policePetite, al_map_rgb(255, 245, 210), centreX, HAUTEUR_BANDEAU_HAUT + 4, ALLEGRO_ALIGN_CENTRE, nomDuQuartier(ligne, colonne));

    dessinerMiniCarte(pJeu);

    /* --- Message au centre --- */
    if (pPartie->dureeMessage > 0 && pPartie->etat != PARTIE_ARRESTATION) {
        largeur = al_get_text_width(pJeu->policeMoyenne, pPartie->message);
        al_draw_filled_rounded_rectangle(centreX - largeur / 2.0f - 20, 70, centreX + largeur / 2.0f + 20, 126, 10, 10,
                                         al_map_rgba(0, 0, 0, 170));
        al_draw_text(pJeu->policeMoyenne, al_map_rgb(255, 255, 255), centreX, 74, ALLEGRO_ALIGN_CENTRE, pPartie->message);
    }

    /* --- Arrestation : gyrophares sur tout l'écran --- */
    if (pPartie->etat == PARTIE_ARRESTATION) {
        al_draw_filled_rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE,
                                 (pPartie->nbImages / 10) % 2 ? al_map_rgba(120, 0, 20, 90) : al_map_rgba(0, 20, 120, 90));
        al_draw_text(pJeu->policeTitre, al_map_rgb(255, 255, 255), centreX, HAUTEUR_FENETRE / 2.0f - 50, ALLEGRO_ALIGN_CENTRE, "ARRÊTÉ !");
    }
}

/* ======================================================================
 * Fonctions publiques
 * ====================================================================== */

void dessinerScene(Jeu *pJeu) {
    const Partie *pPartie = pJeu->partie;
    const Sprites *pS = &pJeu->sprites;
    ALLEGRO_TRANSFORM camera, identite;
    int i, l, c;

    al_clear_to_color(al_map_rgb(20, 18, 30));   /* hors de la carte : nuit noire */

    /* --- Le monde, vu par la caméra qui tourne --- */
    transformationCamera(pPartie, &camera);
    al_use_transform(&camera);
    dessinerVille(pS, pPartie);
    dessinerObjectifs(pPartie);
    for (i = 0; i < NB_MAX_PIETONS; i++) {
        if (pPartie->pietons[i].actif) {
            dessinerPieton(pS, &pPartie->pietons[i], i, pPartie->nbImages);
        }
    }
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (pPartie->vehicules[i].actif) {
            dessinerVehicule(pS, &pPartie->vehicules[i], pPartie->nbImages);
        }
    }
    if (pPartie->joueur.indiceVehicule < 0) {
        dessinerHerosAPied(pS, &pPartie->joueur);
    }
    for (i = 0; i < NB_MAX_PROJECTILES; i++) {
        if (pPartie->projectiles[i].actif) {
            al_draw_bitmap(pS->boulePeinture, pPartie->projectiles[i].x - 7, pPartie->projectiles[i].y - 7, 0);
        }
    }
    dessinerFleche(pPartie, &camera);

    /* --- Les textes posés dans le monde, mais écrits à l'endroit --- */
    al_identity_transform(&identite);
    al_use_transform(&identite);
    dessinerNomsDesMonuments(pJeu, &camera);
    for (i = 0; i < NB_MAX_PIETONS; i++) {
        if (pPartie->pietons[i].actif && pPartie->pietons[i].etat == PIETON_FUIT) {
            texteDansLeMonde(&camera, pJeu->policeTexte, al_map_rgb(255, 255, 255), pPartie->pietons[i].x, pPartie->pietons[i].y + 20, "!");
        }
    }
    if (pPartie->mission.etat == MISSION_AUCUNE && (pPartie->nbImages / 15) % 2) {
        texteDansLeMonde(&camera, pJeu->policeTexte, al_map_rgb(255, 230, 60), centreDeCase(pPartie->mission.colonneCabine),
                         centreDeCase(pPartie->mission.ligneCabine), "DRING !");
    }
    for (l = borner(pixelVersCase(pPartie->cameraY) - 12, 0, NB_LIGNES - 1); l <= borner(pixelVersCase(pPartie->cameraY) + 12, 0, NB_LIGNES - 1); l++) {
        for (c = borner(pixelVersCase(pPartie->cameraX) - 12, 0, NB_COLONNES - 1); c <= borner(pixelVersCase(pPartie->cameraX) + 12, 0, NB_COLONNES - 1); c++) {
            if (typeDeCase(&pPartie->carte, l, c) == CASE_GARAGE || typeDeCase(&pPartie->carte, l, c) == CASE_RECELEUR) {
                texteDansLeMonde(&camera, pJeu->policePetite, al_map_rgb(255, 255, 255), centreDeCase(c), centreDeCase(l) + 10,
                                 typeDeCase(&pPartie->carte, l, c) == CASE_GARAGE ? "PEINTURE" : "RECELEUR");
            }
        }
    }

    /* --- Le HUD, en pixels de l'écran --- */
    dessinerHud(pJeu);
}

void dessinerPartie(Jeu *const pJeu) {
    dessinerScene(pJeu);
    al_flip_display();   /* affiche l'image qui vient d'être dessinée */
}

void dessinerEcranPause(Jeu *const pJeu) {
    const Partie *pPartie = pJeu->partie;
    float echelle = 2.9f;                                                  /* pixels de l'écran par case */
    float largeur = NB_COLONNES * echelle, hauteur = NB_LIGNES * echelle;
    float x0 = (LARGEUR_FENETRE - largeur) / 2, y0 = 70;
    float nomsX[NB_MONUMENTS], nomsY[NB_MONUMENTS], x, y;
    int i, j, nbNoms = 0, chevauche;
    const Monument *pM;

    dessinerScene(pJeu);   /* on redessine la ville figée... */
    al_draw_filled_rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE, al_map_rgba(0, 0, 0, 200));   /* ...sous un voile sombre */
    al_draw_text(pJeu->policeMoyenne, al_map_rgb(255, 255, 255), LARGEUR_FENETRE / 2.0f, 12, ALLEGRO_ALIGN_CENTRE,
                 "PAUSE — le plan de la ville");
    al_draw_scaled_bitmap(pJeu->miniCarte, 0, 0, NB_COLONNES, NB_LIGNES, x0, y0, largeur, hauteur, 0);   /* tout le plan */
    for (i = 0; i < NB_MONUMENTS; i++) {   /* les monuments, et leur nom (s'il ne chevauche pas un nom déjà écrit) */
        pM = monument(i);
        x = x0 + (pM->colonne + pM->largeur / 2.0f) * echelle;
        y = y0 + (pM->ligne + pM->hauteur / 2.0f) * echelle;
        al_draw_filled_circle(x, y, 3, al_map_rgb(255, 230, 60));
        chevauche = 0;
        for (j = 0; j < nbNoms; j++) {
            if (fabsf(nomsX[j] - x) < 120 && fabsf(nomsY[j] - y) < 16) {
                chevauche = 1;
            }
        }
        if (!chevauche) {
            al_draw_text(pJeu->policePetite, al_map_rgb(0, 0, 0), x + 1, y + 5, ALLEGRO_ALIGN_CENTRE, pM->nom);
            al_draw_text(pJeu->policePetite, al_map_rgb(255, 245, 210), x, y + 4, ALLEGRO_ALIGN_CENTRE, pM->nom);
            nomsX[nbNoms] = x;
            nomsY[nbNoms] = y;
            nbNoms++;
        }
    }
    dessinerMarqueur(x0 + pPartie->cameraX / TAILLE_CASE * echelle, y0 + pPartie->cameraY / TAILLE_CASE * echelle,
                     pPartie->cameraAngle, 10);
    al_draw_text(pJeu->policeTexte, al_map_rgb(220, 220, 220), LARGEUR_FENETRE / 2.0f, HAUTEUR_FENETRE - 36,
                 ALLEGRO_ALIGN_CENTRE, "Appuyez sur Espace pour reprendre");
}

void dessinerPause(Jeu *const pJeu) {
    dessinerEcranPause(pJeu);
    al_flip_display();   /* affiche l'image qui vient d'être dessinée */
}

static ALLEGRO_COLOR couleurDuPlan(int typeCase) {
    switch (typeCase) {
        case CASE_ROUTE:    return al_map_rgb(235, 232, 225);
        case CASE_TROTTOIR: return al_map_rgb(200, 196, 188);
        case CASE_BATIMENT: return al_map_rgb(176, 120, 96);
        case CASE_HERBE:
        case CASE_ARBRE:    return al_map_rgb(110, 170, 95);
        case CASE_EAU:      return al_map_rgb(70, 130, 200);
        case CASE_PARKING:  return al_map_rgb(190, 190, 196);
        case CASE_PLACE:    return al_map_rgb(225, 140, 95);
        case CASE_RAIL:     return al_map_rgb(90, 80, 78);
        case CASE_CABINE:   return al_map_rgb(0, 200, 255);
        case CASE_GARAGE:   return al_map_rgb(255, 60, 170);
        case CASE_RECELEUR: return al_map_rgb(60, 220, 140);
        default:            return al_map_rgb(255, 0, 255);
    }
}

ALLEGRO_BITMAP *creerPlan(void) {
    ALLEGRO_BITMAP *image = al_create_bitmap(NB_COLONNES, NB_LIGNES);   /* une image d'un pixel par case */
    Carte carte;
    int ligne, colonne;

    if (image == NULL) {
        return NULL;
    }
    chargerCarte(&carte);
    al_set_target_bitmap(image);   /* on dessine maintenant DANS l'image, et non plus à l'écran */
    al_lock_bitmap(image, ALLEGRO_PIXEL_FORMAT_ANY, ALLEGRO_LOCK_WRITEONLY);   /* accès rapide, pixel par pixel */
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            al_put_pixel(colonne, ligne, couleurDuPlan(carte.cases[ligne][colonne]));
        }
    }
    al_unlock_bitmap(image);
    al_set_target_backbuffer(al_get_current_display());   /* retour au dessin à l'écran */
    return image;
}

void dessinerFinDePartie(Jeu *const pJeu, int score, int rang) {
    float centreX = LARGEUR_FENETRE / 2.0f;

    al_clear_to_color(al_map_rgb(12, 10, 24));
    al_draw_text(pJeu->policeTitre, al_map_rgb(255, 60, 80), centreX, 150, ALLEGRO_ALIGN_CENTRE, "FIN DE PARTIE");
    al_draw_textf(pJeu->policeMoyenne, al_map_rgb(80, 255, 140), centreX, 280, ALLEGRO_ALIGN_CENTRE, "Score : %d $", score);
    if (rang == 0) {
        al_draw_text(pJeu->policeMoyenne, al_map_rgb(255, 210, 40), centreX, 350, ALLEGRO_ALIGN_CENTRE, "NOUVEAU RECORD !");
    } else if (rang > 0) {
        al_draw_textf(pJeu->policeTexte, al_map_rgb(255, 255, 255), centreX, 360, ALLEGRO_ALIGN_CENTRE,
                      "%de place au tableau des meilleurs scores", rang + 1);
    } else {
        al_draw_text(pJeu->policeTexte, al_map_rgb(180, 180, 190), centreX, 360, ALLEGRO_ALIGN_CENTRE,
                     "Pas assez pour entrer dans le top 5… la prochaine fois !");
    }
    al_draw_text(pJeu->policeTexte, al_map_rgb(200, 200, 210), centreX, 500, ALLEGRO_ALIGN_CENTRE, "Entrée : retour au menu");
    al_flip_display();
}

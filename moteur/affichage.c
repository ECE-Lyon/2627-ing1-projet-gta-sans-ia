/*
 * affichage.c — Tout ce qui se dessine pendant la partie (univers Vice Circuit).
 *
 * LA CAMÉRA TOURNE : le héros regarde toujours vers le haut de l'écran, c'est la ville qui tourne.
 * On dessine le monde « à plat », en pixels du monde, à travers une TRANSFORMATION Allegro qui :
 *   1. décale le monde pour que la caméra soit à l'origine (0, 0) ;
 *   2. le fait tourner de -(angle de la caméra) - PI/2 : la direction du héros pointe alors vers le haut ;
 *   3. le place à l'écran au point ANCRE (un peu sous le centre, pour mieux voir devant).
 * Les textes et le HUD, eux, se dessinent sans transformation, directement en pixels de l'écran.
 */
#include <math.h>
#include <stdio.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "affichage.h"
#include "trafic.h"
#include "outils.h"

#define ANCRE_X               (LARGEUR_FENETRE / 2.0f)
#define ANCRE_Y               (HAUTEUR_FENETRE * 0.62f)
#define RAYON_VISIBLE         (13 * TAILLE_CASE)   /* au-delà, rien n'est visible à l'écran : inutile de le dessiner */
#define HAUTEUR_BANDEAU_HAUT  50
#define HAUTEUR_BANDEAU_BAS   40
#define ECHELLE_MINI_CARTE    3                    /* pixels par case sur la mini-carte */
#define OMBRE_X               6.0f                 /* décalage des ombres (le soleil est au nord-ouest) */
#define OMBRE_Y               8.0f

/* ======================================================================
 * Couleurs
 * ====================================================================== */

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

static ALLEGRO_COLOR couleurMiniCarte(int typeCase) {
    switch (typeCase) {
        case CASE_ROUTE:    return al_map_rgb(95, 92, 110);
        case CASE_TROTTOIR: return al_map_rgb(150, 146, 160);
        case CASE_BATIMENT: return al_map_rgb(45, 42, 60);
        case CASE_HERBE:
        case CASE_ARBRE:    return al_map_rgb(50, 120, 75);
        case CASE_EAU:      return al_map_rgb(35, 90, 170);
        case CASE_PARKING:  return al_map_rgb(85, 82, 98);
        case CASE_CABINE:   return al_map_rgb(0, 200, 255);
        case CASE_GARAGE:   return al_map_rgb(255, 60, 170);
        case CASE_RECELEUR: return al_map_rgb(60, 220, 140);
        default:            return al_map_rgb(0, 0, 0);
    }
}

/* ======================================================================
 * La caméra
 * ====================================================================== */

/* Prépare la transformation qui passe des pixels du monde aux pixels de l'écran. */
static void transformationCamera(const Partie *pPartie, ALLEGRO_TRANSFORM *pTransformation) {
    al_identity_transform(pTransformation);
    al_translate_transform(pTransformation, -pPartie->cameraX, -pPartie->cameraY);      /* 1. la caméra à l'origine */
    al_rotate_transform(pTransformation, -pPartie->cameraAngle - (float) (M_PI / 2));   /* 2. le regard vers le haut */
    al_translate_transform(pTransformation, ANCRE_X, ANCRE_Y);                          /* 3. à sa place à l'écran */
}

/* Écrit un texte au-dessus d'un point du monde, toujours à l'endroit (non tourné). */
static void texteDansLeMonde(const ALLEGRO_TRANSFORM *pCamera, const ALLEGRO_FONT *police, ALLEGRO_COLOR couleur,
                             float xMonde, float yMonde, const char *texte) {
    float x = xMonde, y = yMonde;

    al_transform_coordinates(pCamera, &x, &y);    /* position de ce point à l'écran */
    al_draw_text(police, couleur, x, y - 46, ALLEGRO_ALIGN_CENTRE, texte);
}

/* ======================================================================
 * La ville
 * ====================================================================== */

static int estRouteAffichage(const Carte *pCarte, int l, int c) {
    return typeDeCase(pCarte, l, c) == CASE_ROUTE;
}

static int estBatiment(const Carte *pCarte, int l, int c) {
    return typeDeCase(pCarte, l, c) == CASE_BATIMENT;
}

/* Les bâtiments sont découpés en blocs de 4 x 4 cases : chacun reçoit un des toits. */
static int numeroBloc(int ligne, int colonne) {
    return ((ligne + 1) / 4) * 31 + ((colonne + 1) / 4) * 17;
}

/* Dessine une bande (bordure, ombre, tirets) le long d'un bord de case.
 * cote : 0 = haut, 1 = droite, 2 = bas, 3 = gauche. La bande est dessinée « vers l'intérieur » de la case. */
static void bandeLeLongDuBord(ALLEGRO_BITMAP *bande, float x, float y, int cote) {
    float demiLargeur = al_get_bitmap_width(bande) / 2.0f;
    float demiHauteur = al_get_bitmap_height(bande) / 2.0f;
    float milieu = TAILLE_CASE / 2.0f;

    switch (cote) {
        case 0:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + milieu, y + demiHauteur, 0, 0); break;
        case 1:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + TAILLE_CASE - demiHauteur, y + milieu, (float) (M_PI / 2), 0); break;
        case 2:  al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + milieu, y + TAILLE_CASE - demiHauteur, (float) M_PI, 0); break;
        default: al_draw_rotated_bitmap(bande, demiLargeur, demiHauteur, x + demiHauteur, y + milieu, (float) (-M_PI / 2), 0); break;
    }
}

/* Le sol d'une case (première passe). */
static void dessinerSol(const Sprites *pS, const Carte *pCarte, int l, int c, float x, float y) {
    switch (typeDeCase(pCarte, l, c)) {
        case CASE_ROUTE:    al_draw_bitmap(pS->route, x, y, 0); break;
        case CASE_PARKING:  al_draw_bitmap(pS->parking, x, y, 0); break;
        case CASE_HERBE:
        case CASE_ARBRE:    al_draw_bitmap(pS->herbe, x, y, 0); break;
        case CASE_EAU:      al_draw_bitmap(pS->eau, x, y, 0); break;
        case CASE_BATIMENT:
            /* Un morceau 64 x 64 du toit 256 x 256 du bloc : (colonne + 1) % 4 dit lequel. */
            al_draw_bitmap_region(pS->toits[numeroBloc(l, c) % NB_TOITS], ((c + 1) % 4) * TAILLE_CASE,
                                  ((l + 1) % 4) * TAILLE_CASE, TAILLE_CASE, TAILLE_CASE, x, y, 0);
            break;
        default:            al_draw_bitmap(pS->trottoir, x, y, 0); break;   /* trottoir, cabine, garage, receleur */
    }
}

/* Ce qui se pose sur le sol (deuxième passe) : marquages, bordures, ombres des bâtiments, objets. */
static void dessinerDecor(const Partie *pPartie, const Sprites *pS, int l, int c, float x, float y) {
    const Carte *pCarte = &pPartie->carte;
    int type = typeDeCase(pCarte, l, c);
    int voie, voisinL, voisinC, cote;
    int dl[4] = { -1, 0, 1, 0 };   /* haut, droite, bas, gauche */
    int dc[4] = { 0, 1, 0, -1 };

    if (type == CASE_ROUTE) {
        /* Passage piéton sur les cases qui touchent un carrefour (les deux voies, des deux côtés).
         * Les bandes sont parallèles à la circulation : horizontales sur une route est-ouest. */
        voie = voieDeLaCase(pCarte, l, c);
        if (voie >= VOIE_EST && voie <= VOIE_NORD
            && (voieDeLaCase(pCarte, l + deltaLigne(voie), c + deltaColonne(voie)) == VOIE_CARREFOUR
                || voieDeLaCase(pCarte, l - deltaLigne(voie), c - deltaColonne(voie)) == VOIE_CARREFOUR)) {
            al_draw_rotated_bitmap(pS->passage, TAILLE_CASE / 2.0f, TAILLE_CASE / 2.0f, x + TAILLE_CASE / 2.0f, y + TAILLE_CASE / 2.0f,
                                   (voie == VOIE_EST || voie == VOIE_OUEST) ? 0 : (float) (M_PI / 2), 0);
            return;   /* pas de ligne discontinue sur un passage piéton */
        }
        /* Ligne discontinue au milieu des routes de 2 cases (sauf aux carrefours) */
        if (estRouteAffichage(pCarte, l + 1, c) && !estRouteAffichage(pCarte, l - 1, c) && !estRouteAffichage(pCarte, l + 2, c)) {
            al_draw_rotated_bitmap(pS->tirets, TAILLE_CASE / 2.0f, 4, x + TAILLE_CASE / 2.0f, y + TAILLE_CASE, 0, 0);
        }
        if (estRouteAffichage(pCarte, l, c + 1) && !estRouteAffichage(pCarte, l, c - 1) && !estRouteAffichage(pCarte, l, c + 2)) {
            al_draw_rotated_bitmap(pS->tirets, TAILLE_CASE / 2.0f, 4, x + TAILLE_CASE, y + TAILLE_CASE / 2.0f, (float) (M_PI / 2), 0);
        }
        return;
    }
    if (type == CASE_BATIMENT || type == CASE_EAU) {
        return;
    }
    for (cote = 0; cote < 4; cote++) {
        voisinL = l + dl[cote];
        voisinC = c + dc[cote];
        /* Bordure de trottoir côté route */
        if (type != CASE_HERBE && type != CASE_ARBRE && type != CASE_PARKING && estRouteAffichage(pCarte, voisinL, voisinC)) {
            bandeLeLongDuBord(pS->bordure, x, y, cote);
        }
        /* Ombre portée d'un bâtiment voisin (au nord ou à l'ouest : le soleil est au nord-ouest) */
        if ((cote == 0 || cote == 3) && estBatiment(pCarte, voisinL, voisinC)) {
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

static void dessinerVille(Jeu *pJeu, const Partie *pPartie) {
    const Sprites *pS = &pJeu->sprites;
    int ligneDebut = borner(pixelVersCase(pPartie->cameraY - RAYON_VISIBLE), 0, NB_LIGNES - 1);
    int ligneFin = borner(pixelVersCase(pPartie->cameraY + RAYON_VISIBLE), 0, NB_LIGNES - 1);
    int colonneDebut = borner(pixelVersCase(pPartie->cameraX - RAYON_VISIBLE), 0, NB_COLONNES - 1);
    int colonneFin = borner(pixelVersCase(pPartie->cameraX + RAYON_VISIBLE), 0, NB_COLONNES - 1);
    int l, c;

    /* al_hold_bitmap_drawing regroupe les dessins d'images : beaucoup plus rapide pour des centaines de cases. */
    al_hold_bitmap_drawing(true);
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerSol(pS, &pPartie->carte, l, c, caseVersPixel(c), caseVersPixel(l));
        }
    }
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerDecor(pPartie, pS, l, c, caseVersPixel(c), caseVersPixel(l));
        }
    }
    for (l = ligneDebut; l <= ligneFin; l++) {   /* les palmiers débordent sur les cases voisines : en dernier */
        for (c = colonneDebut; c <= colonneFin; c++) {
            if (typeDeCase(&pPartie->carte, l, c) == CASE_ARBRE) {
                al_draw_bitmap(pS->palmier, centreDeCase(c) - 64, centreDeCase(l) - 64, 0);
            }
        }
    }
    al_hold_bitmap_drawing(false);
    for (l = ligneDebut; l <= ligneFin; l++) {
        for (c = colonneDebut; c <= colonneFin; c++) {
            dessinerFeu(pPartie, l, c, caseVersPixel(c), caseVersPixel(l));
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

/* ======================================================================
 * HUD (en pixels de l'écran, sans transformation)
 * ====================================================================== */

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

static void dessinerMiniCarte(Jeu *pJeu, const Partie *pPartie) {
    float x0 = LARGEUR_FENETRE - NB_COLONNES * ECHELLE_MINI_CARTE - 14;
    float y0 = HAUTEUR_FENETRE - HAUTEUR_BANDEAU_BAS - NB_LIGNES * ECHELLE_MINI_CARTE - 12;
    float x, y, hx, hy, a;
    int i;

    al_draw_filled_rectangle(x0 - 4, y0 - 4, x0 + NB_COLONNES * ECHELLE_MINI_CARTE + 4,
                             y0 + NB_LIGNES * ECHELLE_MINI_CARTE + 4, al_map_rgba(0, 0, 0, 180));
    al_draw_bitmap(pJeu->miniCarte, x0, y0, 0);   /* la mini-carte reste orientée au nord */
    al_draw_text(pJeu->policePetite, al_map_rgb(255, 255, 255), x0 + 6, y0 - 2, ALLEGRO_ALIGN_LEFT, "N");
    for (i = 0; i < NB_MAX_VEHICULES; i++) {
        if (pPartie->vehicules[i].actif && pPartie->vehicules[i].role == ROLE_POLICE) {
            al_draw_filled_circle(x0 + pPartie->vehicules[i].x / TAILLE_CASE * ECHELLE_MINI_CARTE,
                                  y0 + pPartie->vehicules[i].y / TAILLE_CASE * ECHELLE_MINI_CARTE, 3,
                                  (pPartie->nbImages / 8) % 2 ? al_map_rgb(255, 40, 60) : al_map_rgb(40, 90, 255));
        }
    }
    if (objectifMission(pPartie, &x, &y)) {
        al_draw_filled_circle(x0 + x / TAILLE_CASE * ECHELLE_MINI_CARTE, y0 + y / TAILLE_CASE * ECHELLE_MINI_CARTE, 3.5f,
                              al_map_rgb(255, 230, 60));
    }
    /* Le héros : une petite flèche blanche dans la direction de son regard */
    hx = x0 + pPartie->joueur.x / TAILLE_CASE * ECHELLE_MINI_CARTE;
    hy = y0 + pPartie->joueur.y / TAILLE_CASE * ECHELLE_MINI_CARTE;
    a = pPartie->joueur.angle;
    al_draw_filled_triangle(hx + cosf(a) * 7, hy + sinf(a) * 7, hx + cosf(a + 2.5f) * 5, hy + sinf(a + 2.5f) * 5,
                            hx + cosf(a - 2.5f) * 5, hy + sinf(a - 2.5f) * 5, al_map_rgb(255, 255, 255));
}

static void dessinerHud(Jeu *pJeu, const Partie *pPartie) {
    char texte[NB_MAX_CARACTERES_MESSAGE];
    float centreX = LARGEUR_FENETRE / 2.0f;
    int i, largeur;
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

    dessinerMiniCarte(pJeu, pPartie);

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
    dessinerVille(pJeu, pPartie);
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
    dessinerHud(pJeu, pPartie);
}

void dessinerPartie(Jeu *const pJeu) {
    dessinerScene(pJeu);
    al_flip_display();   /* affiche l'image qui vient d'être dessinée */
}

void dessinerPause(Jeu *const pJeu) {
    float centreX = LARGEUR_FENETRE / 2.0f;

    dessinerScene(pJeu);
    al_draw_filled_rectangle(0, 0, LARGEUR_FENETRE, HAUTEUR_FENETRE, al_map_rgba(0, 0, 0, 180));
    al_draw_text(pJeu->policeTitre, al_map_rgb(255, 60, 170), centreX, 240, ALLEGRO_ALIGN_CENTRE, "PAUSE");
    al_draw_text(pJeu->policeTexte, al_map_rgb(220, 220, 220), centreX, 350, ALLEGRO_ALIGN_CENTRE,
                 "Appuyez sur Espace pour reprendre");
    al_flip_display();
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

ALLEGRO_BITMAP *creerMiniCarte(void) {
    ALLEGRO_BITMAP *image = al_create_bitmap(NB_COLONNES * ECHELLE_MINI_CARTE, NB_LIGNES * ECHELLE_MINI_CARTE);
    Carte carte;
    int ligne, colonne;

    if (image == NULL) {
        return NULL;
    }
    chargerCarte(&carte);
    al_set_target_bitmap(image);   /* on dessine maintenant DANS l'image, et non plus à l'écran */
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            al_draw_filled_rectangle(colonne * ECHELLE_MINI_CARTE, ligne * ECHELLE_MINI_CARTE,
                                     (colonne + 1) * ECHELLE_MINI_CARTE, (ligne + 1) * ECHELLE_MINI_CARTE,
                                     couleurMiniCarte(carte.cases[ligne][colonne]));
        }
    }
    al_set_target_backbuffer(al_get_current_display());   /* retour au dessin à l'écran */
    return image;
}

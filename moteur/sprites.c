#include <stdio.h>
#include <allegro5/allegro.h>
#include "sprites.h"

#ifndef DOSSIER_ASSETS
#define DOSSIER_ASSETS "../assets/"
#endif

/* Le nom du fichier qui n'a pas pu être chargé (pour le message d'erreur). */
static char fichierManquant[200];

/* Charge une image du dossier assets/images/. En cas d'échec, retient son nom. */
static ALLEGRO_BITMAP *chargerImage(const char *nom) {
    char chemin[300];
    ALLEGRO_BITMAP *image;

    snprintf(chemin, sizeof chemin, "%simages/%s", DOSSIER_ASSETS, nom);
    image = al_load_bitmap(chemin);
    if (image == NULL && fichierManquant[0] == '\0') {
        snprintf(fichierManquant, sizeof fichierManquant, "%s", chemin);
    }
    return image;
}

const char *chargerSprites(Sprites *pSprites) {
    const char *modeles[NB_MODELES_SPRITES] = { "berline", "sport", "camionnette", "police" };
    char nom[100];
    int i;
    int anciensReglages = al_get_new_bitmap_flags();

    fichierManquant[0] = '\0';
    /* Filtrage « linéaire » : les images restent lisses quand elles sont tournées ou agrandies. */
    al_set_new_bitmap_flags(anciensReglages | ALLEGRO_MIN_LINEAR | ALLEGRO_MAG_LINEAR);

    pSprites->route = chargerImage("sol-route.png");
    pSprites->trottoir = chargerImage("sol-trottoir.png");
    pSprites->herbe = chargerImage("sol-herbe.png");
    pSprites->eau = chargerImage("sol-eau.png");
    pSprites->parking = chargerImage("sol-parking.png");
    pSprites->tirets = chargerImage("sol-tirets.png");
    pSprites->passage = chargerImage("sol-passage.png");
    pSprites->bordure = chargerImage("sol-bordure.png");
    pSprites->ombreBord = chargerImage("sol-ombre-bord.png");
    pSprites->cabine = chargerImage("cabine.png");
    pSprites->garage = chargerImage("garage.png");
    pSprites->receleur = chargerImage("receleur.png");
    pSprites->place = chargerImage("sol-place.png");
    pSprites->rail = chargerImage("sol-rail.png");
    pSprites->arbre = chargerImage("arbre.png");
    for (i = 0; i < NB_MONUMENTS; i++) {
        snprintf(nom, sizeof nom, "monument-%s.png", monument(i)->image);
        pSprites->monuments[i] = chargerImage(nom);
    }
    for (i = 0; i < NB_TOITS; i++) {
        snprintf(nom, sizeof nom, "toit-%d.png", i);
        pSprites->toits[i] = chargerImage(nom);
    }
    for (i = 0; i < NB_MODELES_SPRITES; i++) {
        snprintf(nom, sizeof nom, "voiture-%s-teinte.png", modeles[i]);
        pSprites->voitureTeinte[i] = chargerImage(nom);
        snprintf(nom, sizeof nom, "voiture-%s-details.png", modeles[i]);
        pSprites->voitureDetails[i] = chargerImage(nom);
        snprintf(nom, sizeof nom, "voiture-%s-ombre.png", modeles[i]);
        pSprites->voitureOmbre[i] = chargerImage(nom);
    }
    pSprites->gyrophare[0] = chargerImage("gyrophare-0.png");
    pSprites->gyrophare[1] = chargerImage("gyrophare-1.png");
    for (i = 0; i < NB_IMAGES_MARCHE; i++) {
        snprintf(nom, sizeof nom, "heros-%d.png", i);
        pSprites->heros[i] = chargerImage(nom);
        snprintf(nom, sizeof nom, "pieton-%d-teinte.png", i);
        pSprites->pietonTeinte[i] = chargerImage(nom);
    }
    pSprites->pietonTete = chargerImage("pieton-tete.png");
    pSprites->ombrePersonnage = chargerImage("ombre-personnage.png");
    pSprites->etoile = chargerImage("etoile.png");
    pSprites->fumee = chargerImage("fumee.png");
    pSprites->tachePeinture = chargerImage("tache-peinture.png");
    pSprites->boulePeinture = chargerImage("boule-peinture.png");

    al_set_new_bitmap_flags(anciensReglages);
    return fichierManquant[0] != '\0' ? fichierManquant : NULL;
}

/* al_destroy_bitmap(NULL) ne fait rien : pas besoin de tester chaque image. */
void libererSprites(Sprites *pSprites) {
    int i;

    al_destroy_bitmap(pSprites->route);
    al_destroy_bitmap(pSprites->trottoir);
    al_destroy_bitmap(pSprites->herbe);
    al_destroy_bitmap(pSprites->eau);
    al_destroy_bitmap(pSprites->parking);
    al_destroy_bitmap(pSprites->tirets);
    al_destroy_bitmap(pSprites->passage);
    al_destroy_bitmap(pSprites->bordure);
    al_destroy_bitmap(pSprites->ombreBord);
    al_destroy_bitmap(pSprites->cabine);
    al_destroy_bitmap(pSprites->garage);
    al_destroy_bitmap(pSprites->receleur);
    al_destroy_bitmap(pSprites->place);
    al_destroy_bitmap(pSprites->rail);
    al_destroy_bitmap(pSprites->arbre);
    for (i = 0; i < NB_MONUMENTS; i++) {
        al_destroy_bitmap(pSprites->monuments[i]);
    }
    for (i = 0; i < NB_TOITS; i++) {
        al_destroy_bitmap(pSprites->toits[i]);
    }
    for (i = 0; i < NB_MODELES_SPRITES; i++) {
        al_destroy_bitmap(pSprites->voitureTeinte[i]);
        al_destroy_bitmap(pSprites->voitureDetails[i]);
        al_destroy_bitmap(pSprites->voitureOmbre[i]);
    }
    al_destroy_bitmap(pSprites->gyrophare[0]);
    al_destroy_bitmap(pSprites->gyrophare[1]);
    for (i = 0; i < NB_IMAGES_MARCHE; i++) {
        al_destroy_bitmap(pSprites->heros[i]);
        al_destroy_bitmap(pSprites->pietonTeinte[i]);
    }
    al_destroy_bitmap(pSprites->pietonTete);
    al_destroy_bitmap(pSprites->ombrePersonnage);
    al_destroy_bitmap(pSprites->etoile);
    al_destroy_bitmap(pSprites->fumee);
    al_destroy_bitmap(pSprites->tachePeinture);
    al_destroy_bitmap(pSprites->boulePeinture);
}

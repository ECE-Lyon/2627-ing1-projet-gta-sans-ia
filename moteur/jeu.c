#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include "jeu.h"
#include "affichage.h"

/* Dossier des images et polices. CMake le définit avec le chemin complet du projet,
 * pour que le jeu les trouve quel que soit le dossier depuis lequel CLion le lance. */
#ifndef DOSSIER_ASSETS
#define DOSSIER_ASSETS "../assets/"
#endif

/* Les caractères présents dans les polices du jeu, par plages [début, fin] de codes Unicode :
 * ASCII, lettres accentuées (Latin-1), œ/Œ, tirets – —, apostrophe ’, points de suspension …
 * Cet ordre doit être le même que dans assets/polices/generer_polices_bitmap.py. */
#define NB_PLAGES_POLICE 6

/* Charge une police « bitmap » : une image PNG où chaque caractère est dessiné dans une case.
 * (Le module TTF d'Allegro n'est pas compilé : il demanderait la bibliothèque FreeType.) */
static ALLEGRO_FONT *chargerPolice(const char *fichier) {
    int plages[2 * NB_PLAGES_POLICE] = { 32, 126, 160, 255, 338, 339, 8211, 8212, 8217, 8217, 8230, 8230 };
    ALLEGRO_FONT *police = NULL;
    ALLEGRO_BITMAP *image = al_load_bitmap(fichier);   /* charge l'image (module image) */

    if (image != NULL) {
        police = al_grab_font_from_bitmap(image, NB_PLAGES_POLICE, plages);   /* découpe les caractères */
        al_destroy_bitmap(image);   /* la police a fait sa propre copie : on peut libérer l'image */
    }
    return police;
}

/* Arrête le programme avec un message clair si une initialisation a échoué.
 * (On n'utilise pas assert : il est supprimé quand on compile en mode Release.) */
static void verifier(bool ok, const char *quoi) {
    if (!ok) {
        fprintf(stderr, "ERREUR : impossible de %s.\n", quoi);
        exit(EXIT_FAILURE);
    }
}

void initialiserJeu(Jeu *const pJeu) {
    const char *fichier;

    verifier(al_init(), "initialiser Allegro");
    verifier(al_init_primitives_addon(), "initialiser le module de dessin (primitives)");
    verifier(al_install_keyboard(), "installer le clavier");
    verifier(al_init_image_addon(), "initialiser le module des images");
    al_init_font_addon();                                   /* module des polices */

    pJeu->fenetre = al_create_display(LARGEUR_FENETRE, HAUTEUR_FENETRE);   /* ouvre la fenêtre */
    verifier(pJeu->fenetre != NULL, "creer la fenetre");
    al_set_window_title(pJeu->fenetre, NOM_DU_JEU);   /* titre de la fenêtre */

    pJeu->timer = al_create_timer(1.0 / IMAGES_PAR_SECONDE);   /* un "tic" toutes les 1/60 s */
    verifier(pJeu->timer != NULL, "creer le minuteur");

    pJeu->fifo = al_create_event_queue();
    verifier(pJeu->fifo != NULL, "creer la file d'evenements");
    /* On branche sur la file les trois sources d'événements qui nous intéressent : */
    al_register_event_source(pJeu->fifo, al_get_display_event_source(pJeu->fenetre));   /* fermeture de la fenêtre */
    al_register_event_source(pJeu->fifo, al_get_timer_event_source(pJeu->timer));       /* tics du minuteur */
    al_register_event_source(pJeu->fifo, al_get_keyboard_event_source());               /* touches du clavier */

    pJeu->policeTitre = chargerPolice(DOSSIER_ASSETS "polices/bangers-72.png");
    pJeu->policeMoyenne = chargerPolice(DOSSIER_ASSETS "polices/bangers-40.png");
    pJeu->policeTexte = chargerPolice(DOSSIER_ASSETS "polices/bangers-26.png");
    pJeu->policePetite = chargerPolice(DOSSIER_ASSETS "polices/bangers-14.png");
    verifier(pJeu->policeTitre != NULL && pJeu->policeMoyenne != NULL && pJeu->policeTexte != NULL
             && pJeu->policePetite != NULL, "charger les polices du dossier " DOSSIER_ASSETS "polices/");

    fichier = chargerSprites(&pJeu->sprites);   /* les images de assets/images/ */
    if (fichier != NULL) {
        fprintf(stderr, "ERREUR : impossible de charger l'image %s.\n", fichier);
        exit(EXIT_FAILURE);
    }

    pJeu->miniCarte = creerMiniCarte();   /* la carte ne change pas : on la dessine une fois pour toutes */
    verifier(pJeu->miniCarte != NULL, "creer l'image de la mini-carte");

    pJeu->partie = NULL;   /* aucune partie pour l'instant */
    initialiserTableauScores(&pJeu->scores);

    al_start_timer(pJeu->timer);   /* le minuteur commence à envoyer ses tics */
}

void libererMemoireJeu(Jeu *const pJeu) {
    al_destroy_font(pJeu->policeTitre);
    al_destroy_font(pJeu->policeMoyenne);
    al_destroy_font(pJeu->policeTexte);
    al_destroy_font(pJeu->policePetite);
    al_destroy_bitmap(pJeu->miniCarte);
    libererSprites(&pJeu->sprites);
    al_destroy_timer(pJeu->timer);
    al_destroy_event_queue(pJeu->fifo);
    al_destroy_display(pJeu->fenetre);
    free(pJeu->partie);   /* free(NULL) ne fait rien : pas besoin de tester */
    pJeu->partie = NULL;
}

bool mettreEnPause(Jeu *const pJeu) {
    ALLEGRO_EVENT event;

    dessinerPause(pJeu);
    while (true) {
        /* On continue de vider la file (important), sinon les tics du minuteur s'y accumulent. */
        al_wait_for_event(pJeu->fifo, &event);
        switch (event.type) {
            case ALLEGRO_EVENT_KEY_DOWN:
                if (event.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                    return false;
                }
                break;
            case ALLEGRO_EVENT_DISPLAY_CLOSE:
                return true;
            default:
                break;   /* les autres événements sont ignorés pendant la pause */
        }
    }
}

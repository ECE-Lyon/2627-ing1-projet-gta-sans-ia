#include <stdio.h>
#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include "jeu.h"
#include "affichage.h"

/* Dossier des images et polices. CMake le définit avec le chemin complet du projet,
 * pour que le jeu les trouve quel que soit le dossier depuis lequel CLion le lance. */
#ifndef DOSSIER_ASSETS
#define DOSSIER_ASSETS "../assets/"
#endif

/* La police du jeu (Bangers), au format TrueType : une seule police, chargée à plusieurs tailles. */
#define FICHIER_POLICE DOSSIER_ASSETS "polices/Bangers-Regular.ttf"

/* Charge la police du jeu à la taille demandée (en pixels). Renvoie NULL si le fichier est introuvable. */
static ALLEGRO_FONT *chargerPolice(int taille) {
    return al_load_ttf_font(FICHIER_POLICE, taille, 0);   /* lit le fichier .ttf (module TTF) */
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
    verifier(al_init_ttf_addon(), "initialiser le module des polices TTF");   /* lecture des fichiers .ttf */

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

    pJeu->policeTitre = chargerPolice(72);
    pJeu->policeMoyenne = chargerPolice(40);
    pJeu->policeTexte = chargerPolice(26);
    pJeu->policePetite = chargerPolice(14);
    verifier(pJeu->policeTitre != NULL && pJeu->policeMoyenne != NULL && pJeu->policeTexte != NULL
             && pJeu->policePetite != NULL, "charger la police " FICHIER_POLICE);

    fichier = chargerSprites(&pJeu->sprites);   /* les images de assets/images/ (moteur/sprites.c) */
    if (fichier != NULL) {
        fprintf(stderr, "ERREUR : impossible de charger l'image %s.\n", fichier);
        exit(EXIT_FAILURE);
    }
    pJeu->miniCarte = creerPlan();   /* le plan de Lyon, pour la mini-carte */
    verifier(pJeu->miniCarte != NULL, "creer le plan de la ville");

    pJeu->partie = NULL;   /* aucune partie pour l'instant */
    initialiserTableauScores(&pJeu->scores);

    al_start_timer(pJeu->timer);   /* le minuteur commence à envoyer ses tics */
}

void libererMemoireJeu(Jeu *const pJeu) {
    al_destroy_font(pJeu->policeTitre);
    al_destroy_font(pJeu->policeMoyenne);
    al_destroy_font(pJeu->policeTexte);
    al_destroy_font(pJeu->policePetite);
    libererSprites(&pJeu->sprites);
    al_destroy_bitmap(pJeu->miniCarte);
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

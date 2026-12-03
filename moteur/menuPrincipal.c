#include <stdlib.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include "menuPrincipal.h"
#include "boucleDePartie.h"

void menuPrincipal(Jeu *const pJeu) {
    ALLEGRO_EVENT event;
    bool fin = false;

    while (!fin) {
        al_wait_for_event(pJeu->fifo, &event);   /* attend le prochain événement */
        switch (event.type) {
            case ALLEGRO_EVENT_DISPLAY_CLOSE:     /* clic sur la croix de la fenêtre */
                fin = true;
                break;
            case ALLEGRO_EVENT_KEY_DOWN:          /* une touche vient d'être enfoncée */
                fin = toucheEnfonceeDansMenuPrincipal(pJeu, event.keyboard.keycode);
                break;
            case ALLEGRO_EVENT_TIMER:             /* tic du minuteur : on redessine */
                dessinerMenuPrincipal(pJeu);
                break;
            default:
                break;
        }
    }
}

bool toucheEnfonceeDansMenuPrincipal(Jeu *const pJeu, int const keycode) {
    switch (keycode) {
        case ALLEGRO_KEY_1:
        case ALLEGRO_KEY_PAD_1:
            return nouvellePartie(pJeu);         /* true si la fenêtre a été fermée pendant la partie */
        case ALLEGRO_KEY_2:
        case ALLEGRO_KEY_PAD_2:
            if (pJeu->partie != NULL) {
                return jouerPartie(pJeu);
            }
            return false;
        case ALLEGRO_KEY_ESCAPE:
            return true;
        default:
            return false;
    }
}

void dessinerMenuPrincipal(Jeu *const pJeu) {
    float centreX = LARGEUR_FENETRE / 2.0f;
    float soleilY = 330;
    float y;
    int i;

    /* --- Décor : coucher de soleil rétro sur la mer --- */
    al_clear_to_color(al_map_rgb(20, 12, 40));                                                    /* ciel nocturne */
    al_draw_filled_circle(centreX, soleilY, 170, al_map_rgb(255, 110, 70));                       /* soleil */
    for (i = 0; i < 7; i++) {                                                                     /* rayures du soleil */
        al_draw_filled_rectangle(centreX - 180, soleilY + 20 + i * 22, centreX + 180, soleilY + 26 + i * 25,
                                 al_map_rgb(20, 12, 40));
    }
    al_draw_filled_rectangle(0, soleilY + 120, LARGEUR_FENETRE, HAUTEUR_FENETRE, al_map_rgb(30, 15, 60));   /* mer */
    for (i = 0; i < 8; i++) {                                                                     /* reflets */
        al_draw_line(centreX - 160 + i * 12, soleilY + 140 + i * 18, centreX + 160 - i * 12, soleilY + 140 + i * 18,
                     al_map_rgba(255, 60, 170, 120), 2);
    }

    /* --- Titre --- */
    al_draw_text(pJeu->policeTitre, al_map_rgb(0, 210, 255), centreX + 4, 64, ALLEGRO_ALIGN_CENTRE, NOM_DU_JEU);   /* ombre cyan */
    al_draw_text(pJeu->policeTitre, al_map_rgb(255, 60, 170), centreX, 60, ALLEGRO_ALIGN_CENTRE, NOM_DU_JEU);
    al_draw_text(pJeu->policeTexte, al_map_rgb(255, 230, 200), centreX, 150, ALLEGRO_ALIGN_CENTRE, SLOGAN_DU_JEU);

    /* --- Choix --- */
    y = 470;
    al_draw_text(pJeu->policeMoyenne, al_map_rgb(255, 255, 255), centreX, y, ALLEGRO_ALIGN_CENTRE, "1 : Nouvelle partie");
    if (pJeu->partie != NULL) {
        y += 50;
        al_draw_text(pJeu->policeMoyenne, al_map_rgb(255, 255, 255), centreX, y, ALLEGRO_ALIGN_CENTRE, "2 : Reprendre la partie");
    }
    al_draw_text(pJeu->policeTexte, al_map_rgb(200, 190, 230), centreX, y + 60, ALLEGRO_ALIGN_CENTRE, "Échap : Quitter");

    /* --- Commandes, à gauche --- */
    al_draw_text(pJeu->policeTexte, al_map_rgb(0, 210, 255), 40, 470, ALLEGRO_ALIGN_LEFT, "COMMANDES");
    al_draw_text(pJeu->policeTexte, al_map_rgb(230, 230, 240), 40, 505, ALLEGRO_ALIGN_LEFT, "Haut / bas : avancer, reculer");
    al_draw_text(pJeu->policeTexte, al_map_rgb(230, 230, 240), 40, 535, ALLEGRO_ALIGN_LEFT, "Gauche / droite : tourner");
    al_draw_text(pJeu->policeTexte, al_map_rgb(230, 230, 240), 40, 565, ALLEGRO_ALIGN_LEFT, "E : véhicule   F : peinture");
    al_draw_text(pJeu->policeTexte, al_map_rgb(230, 230, 240), 40, 595, ALLEGRO_ALIGN_LEFT, "Espace : pause   Échap : menu");

    /* --- Meilleurs scores, à droite --- */
    al_draw_text(pJeu->policeTexte, al_map_rgb(255, 210, 40), LARGEUR_FENETRE - 40, 470, ALLEGRO_ALIGN_RIGHT, "MEILLEURS SCORES");
    if (pJeu->scores.nbScores == 0) {
        al_draw_text(pJeu->policeTexte, al_map_rgb(200, 190, 230), LARGEUR_FENETRE - 40, 505, ALLEGRO_ALIGN_RIGHT, "aucun pour l'instant");
    }
    for (i = 0; i < pJeu->scores.nbScores; i++) {
        al_draw_textf(pJeu->policeTexte, al_map_rgb(230, 230, 240), LARGEUR_FENETRE - 40, 505 + i * 30, ALLEGRO_ALIGN_RIGHT,
                      "%d.   %d $", i + 1, pJeu->scores.scores[i]);
    }

    al_flip_display();   /* affiche à l'écran tout ce qui vient d'être dessiné */
}

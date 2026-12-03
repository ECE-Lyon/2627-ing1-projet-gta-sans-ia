/*
 * entrees.h — L'état du clavier, tel que la logique le voit.
 *
 * Le moteur reçoit les événements clavier d'Allegro (touche enfoncée, touche relâchée)
 * et tient cette structure à jour. La logique ne connaît donc jamais Allegro :
 * elle sait seulement quelles touches sont appuyées.
 * Chaque champ vaut 1 (vrai) ou 0 (faux).
 */
#ifndef ENTREES_H
#define ENTREES_H

typedef struct {
    int haut;       /* flèche haut maintenue : marcher vers le haut / accélérer */
    int bas;        /* flèche bas maintenue : marcher vers le bas / freiner puis reculer */
    int gauche;     /* flèche gauche maintenue : marcher / tourner à gauche */
    int droite;     /* flèche droite maintenue : marcher / tourner à droite */
    int action;     /* touche E : vaut 1 UNIQUEMENT pendant l'image où on vient de l'enfoncer */
    int tir;        /* touche F (pistolet à peinture) : même principe que action */
} Entrees;

#endif

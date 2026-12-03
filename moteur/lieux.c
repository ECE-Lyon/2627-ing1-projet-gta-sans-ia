/*
 * lieux.c — Les monuments et les quartiers de Lyon (écrit par assets/carte/generer_carte.py : ne pas modifier à la main).
 */
#include <stddef.h>
#include "lieux.h"

const Monument *monument(int numero) {
    static const Monument monuments[NB_MONUMENTS] = {
        { "basilique", "Basilique de Fourvière", 78, 46, 6, 9 },
        { "tour_metallique", "Tour métallique", 72, 45, 3, 3 },
        { "theatres", "Théâtres romains", 93, 45, 6, 10 },
        { "cathedrale", "Cathédrale Saint-Jean", 98, 65, 6, 4 },
        { "hotel_de_ville", "Hôtel de Ville", 69, 101, 5, 6 },
        { "opera", "Opéra", 69, 108, 4, 3 },
        { "statue", "Statue de Louis XIV", 101, 93, 2, 2 },
        { "hotel_dieu", "Grand Hôtel-Dieu", 99, 101, 8, 3 },
        { "gare_perrache", "Gare de Perrache", 133, 87, 4, 10 },
        { "musee_confluences", "Musée des Confluences", 193, 87, 5, 7 },
        { "gare_part_dieu", "Gare Part-Dieu", 79, 199, 14, 6 },
        { "tour_part_dieu", "Tour Part-Dieu « le Crayon »", 82, 180, 3, 3 },
        { "incity", "Tour Incity", 89, 175, 3, 3 },
        { "halle_tony_garnier", "Halle Tony Garnier", 179, 115, 5, 14 },
        { "stade_gerland", "Stade de Gerland", 191, 123, 8, 11 },
        { "serres", "Grandes serres", 32, 163, 3, 8 },
        { "cite_internationale", "Cité internationale", 3, 161, 4, 26 },
        { "ece", "Campus ECE", 112, 134, 3, 5 }
    };
    return (numero >= 0 && numero < NB_MONUMENTS) ? &monuments[numero] : NULL;
}

const char *nomDuQuartier(int ligne, int colonne) {
    static const Quartier quartiers[] = {
        { "Place Bellecour", 95, 108, 84, 105 },
        { "Place des Terreaux", 66, 73, 85, 108 },
        { "Vieux Lyon", 64, 120, 62, 76 },
        { "Fourvière", 60, 132, 30, 62 },
        { "Perrache", 126, 148, 82, 108 },
        { "Confluence", 148, 210, 80, 104 },
        { "Presqu'île", 60, 126, 78, 110 },
        { "Les pentes de la Croix-Rousse", 38, 60, 70, 118 },
        { "La Croix-Rousse", 2, 38, 56, 130 },
        { "Vaise", 2, 64, 2, 52 },
        { "Parc de la Tête d'Or", 8, 44, 146, 198 },
        { "Cité internationale", 0, 8, 146, 200 },
        { "Brotteaux", 44, 78, 120, 200 },
        { "Part-Dieu", 78, 102, 160, 214 },
        { "La Guillotière", 102, 150, 112, 160 },
        { "Gerland", 150, 218, 100, 200 },
        { "Saint-Just", 64, 218, 2, 30 },
        { "Sainte-Foy", 132, 218, 30, 80 },
        { "Montchat", 100, 218, 200, 238 },
        { "Villeurbanne", 2, 100, 212, 238 },
        { "Lyon 3e", 100, 150, 160, 214 },
        { "Les berges du Rhône", 0, 219, 100, 160 }
    };
    int i;

    for (i = 0; i < (int) (sizeof quartiers / sizeof quartiers[0]); i++) {
        if (ligne >= quartiers[i].ligne0 && ligne <= quartiers[i].ligne1
            && colonne >= quartiers[i].colonne0 && colonne <= quartiers[i].colonne1) {
            return quartiers[i].nom;
        }
    }
    return "Lyon";
}

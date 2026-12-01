/*
 * carte.c — Le plan de la ville, sa conversion en cases, et les collisions avec le décor.
 *
 * Le plan est écrit « en texte » : une chaîne de caractères par ligne de la carte,
 * un caractère par case (gardez exactement NB_COLONNES caractères par ligne et NB_LIGNES lignes) :
 *     '.' route     ':' trottoir     '#' bâtiment     ',' herbe     'T' palmier
 *     '~' eau       'P' parking      'C' cabine       'G' garage de peinture    'R' receleur
 */
#include "carte.h"
#include "outils.h"

int convertirSymbole(char symbole) {
    switch (symbole) {
        case '.': return CASE_ROUTE;
        case ':': return CASE_TROTTOIR;
        case '#': return CASE_BATIMENT;
        case ',': return CASE_HERBE;
        case 'T': return CASE_ARBRE;
        case '~': return CASE_EAU;
        case 'P': return CASE_PARKING;
        case 'C': return CASE_CABINE;
        case 'G': return CASE_GARAGE;
        case 'R': return CASE_RECELEUR;
        default:  return CASE_INCONNUE;
    }
}

void chargerCarte(Carte *pCarte) {
    char plan[NB_LIGNES][NB_COLONNES + 1] = {
        "..............................................................",
        "..............................................................",
        "..::::C:::::..::::::::::..::::::::::..::::::::::..::::::::::..",
        "..:########:..:########:..:########:..:########:..:T,,,T,,,:..",
        "..:########:..:########:..:########:..:########:..:,,,,,,,,:..",
        "..:########:..:########:..:########:..:########:..:,,T,,,T,:..",
        "..:########:..:########:..:########:..:########:..:,,,,,,,,:..",
        "..:########:..:########:..:########:..:########:..:T,,,T,,,:..",
        "..:########:..:########:..:########:..:########:..:,,,,,,,,:..",
        "..:########:..:########:..:########:..:########:..:,,T,,,T,:..",
        "..:########:..:########:..:########:..:########:..:,,,,,,,,:..",
        "..::::::::::..::::::::::..::::G:::::..::::::::::..::::::::::..",
        "..............................................................",
        "..............................................................",
        "..::::::::::..::::::::::..::::C:::::..::::::::::..::::::R:::..",
        "..:########:..:,,,,,,,,:..:########:..:########:..:########:..",
        "..:########:..:,T,,,T,,:..:########:..:########:..:########:..",
        "..:########:..:,,,,,,,T:..:########:..:########:..:########:..",
        "..:########:..:,,,T,,,,:..:########:..:########:..:########:..",
        "..:########:..:,,,,,,,,:..:########:..:########:..:########:..",
        "..:########:..:,T,,,,T,:..:########:..:########:..:########:..",
        "..:########:..:,,,T,,,,:..:########:..:########:..:########:..",
        "..:########:..:T,,,,,,,:..:########:..:########:..:########:..",
        "..:::::C::::..::::::::::..::::::::::..::::::::::..::::::::::..",
        "..............................................................",
        "..............................................................",
        "..::::::::::..::::::::::..::::::::::..::::::::::..::C:::::::..",
        "..:########:..:########:..:########:..:,,,,,,,,:..:########:..",
        "..:########:..:########:..:########:..:,~~~~~~,:..:########:..",
        "..:########:..:########:..:########:..:,~~~~~~,:..:########:..",
        "..:########:..:########:..:########:..:,~~~~~~,:..:########:..",
        "..:########:..:########:..:########:..:,~~~~~~,:..:########:..",
        "..:########:..:########:..:########:..:,~~~~~~,:..:########:..",
        "..:########:..:########:..:########:..:,~~~~~~,:..:########:..",
        "..:########:..:########:..:########:..:,,,,,,,,:..:########:..",
        "..::::::G:::..::::::::::..::::::::::..::::::::::..::::::::::..",
        "..............................................................",
        "..............................................................",
        "..::::::::::..::::::C:::..::::::::::..::::::::::..::::::::::..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..:PPPPPPPP:..:########:..:########:..:########:..:########:..",
        "..::::::::::..::::::::::..::R:::::::..::::::C:::..::::::::::..",
        "..............................................................",
        "..............................................................",
    };
    int ligne, colonne;

    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            pCarte->cases[ligne][colonne] = convertirSymbole(plan[ligne][colonne]);
        }
    }
}

int typeDeCase(const Carte *pCarte, int ligne, int colonne) {
    if (!estDansIntervalle(ligne, 0, NB_LIGNES - 1) || !estDansIntervalle(colonne, 0, NB_COLONNES - 1)) {
        return CASE_INCONNUE;
    }
    return pCarte->cases[ligne][colonne];
}

int estSurLaCarte(int ligne, int colonne) {
    return ligne >= 0 && ligne < NB_LIGNES && colonne >= 0 && colonne < NB_COLONNES;
}

int typeDeCaseAuPixel(const Carte *pCarte, float x, float y) {
    return typeDeCase(pCarte, pixelVersCase(y), pixelVersCase(x));
}

/* ===== ÉTAPE 1 (bloc B) — Partie 2 ===== */

/* ===== TODO(etudiant) — Bloc B — Partie 2 : Ne pas traverser les murs ========================================
 * But       : estPraticable : 1 si on peut se trouver sur ce type de case (route, trottoir, herbe, parking, cabine,
 *             garage, receleur), 0 sinon (bâtiment, palmier, eau, et CASE_INCONNUE, c'est-à-dire hors de la carte).
 *             zoneLibre : 1 si le carré centré en (x, y), de demi-côté demiCote, ne touche que des cases praticables.
 * Reçoit    : estPraticable : un type de case (CASE_...). zoneLibre : la carte (non modifiée), le centre (x, y) et le
 *             demi-côté du carré, en pixels. Le carré est toujours plus petit qu'une case.
 * Renvoie   : 1 ou 0.
 * Exemples  : estPraticable(CASE_ROUTE) -> 1 ; estPraticable(CASE_EAU) -> 0
 *             zoneLibre au milieu d'une route -> 1 ; carré qui dépasse d'un pixel dans un immeuble -> 0
 * Pistes    : Comment connaître le type de la case sous un pixel (regardez carte.h) ?
 *             Si le carré est plus petit qu'une case, suffit-il de tester ses 4 coins ? Pourquoi ?
 * Tests     : tests/test_joueur.c -> testCasesPraticables, testZoneLibreAuBordDUnImmeuble, testNeTraversePasLesBatiments
 * Indices   : docs/indices/bloc-B.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
int estPraticable(int typeCase) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) typeCase;
    return 1;
}

/* TODO(etudiant) — Bloc B — Partie 2 (même spécification que estPraticable) */
int zoneLibre(const Carte *pCarte, float x, float y, float demiCote) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pCarte;
    (void) x;
    (void) y;
    (void) demiCote;
    return 1;
}

/* ===== Étapes 2 et 3 ===== */

int trouverCaseAuHasard(const Carte *pCarte, int typeCherche, int *pLigne, int *pColonne) {
    int ligne, colonne, numero;
    int nbCases = 0;

    /* 1. On compte les cases du type cherché. */
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            nbCases += pCarte->cases[ligne][colonne] == typeCherche;
        }
    }
    if (nbCases == 0) {
        return 0;   /* ce type de case n'existe pas sur la carte */
    }
    /* 2. On en tire une au hasard (la numéro « numero »), puis 3. on va la chercher.
     * (Tirer des cases au hasard jusqu'à tomber sur la bonne serait très long pour un type rare,
     *  comme les 2 garages parmi 3100 cases, et pourrait échouer.) */
    numero = hasardEntre(0, nbCases - 1);
    for (ligne = 0; ligne < NB_LIGNES; ligne++) {
        for (colonne = 0; colonne < NB_COLONNES; colonne++) {
            if (pCarte->cases[ligne][colonne] == typeCherche) {
                if (numero == 0) {
                    *pLigne = ligne;
                    *pColonne = colonne;
                    return 1;
                }
                numero--;
            }
        }
    }
    return 0;   /* impossible : on a compté au moins numero + 1 cases */
}

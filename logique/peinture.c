/*
 * peinture.c — ÉTAPE 4 (au choix) : le pistolet à peinture (touche F).
 * Une boule de peinture aveugle une voiture de police, fait s'arrêter un automobiliste,
 * ou repeint un passant qui voit des étoiles. Personne n'est blessé : c'est un dessin animé.
 */
#include <math.h>
#include "partie.h"
#include "outils.h"

/* ===== TODO(etudiant) — Bloc G — Partie 1 : Tirer ============================================================
 * But       : Lancer une boule de peinture dans la direction du regard du héros (joueur.angle), dans la première case
 *             libre (actif == 0) du tableau des projectiles. Elle part du bord du héros (TAILLE_HEROS pixels devant lui)
 *             ou, en voiture, de l'avant du véhicule (longueur / 2 + 6) ; sa vitesse est VITESSE_PROJECTILE, plus la
 *             vitesse de la voiture si elle avance. Durée : DUREE_PROJECTILE ; compteurTir = CADENCE_TIR. Tableau plein :
 *             rien ne se passe.
 * Reçoit    : pPartie (modifiée).
 * Renvoie   : rien.
 * Exemples  : héros à pied regardant vers l'est -> boule en (x + TAILLE_HEROS, y), vx = VITESSE_PROJECTILE, vy = 0
 *             en voiture à la vitesse 5 -> vx = VITESSE_PROJECTILE + 5
 * Pistes    : Comment s'arrêter dès qu'on a trouvé la première case libre ? Fonctions utiles : vehiculeDuHeros, caracteristiquesModele.
 * Tests     : tests/test_peinture.c -> testTirDevantLeHeros, testTirDansUneCaseLibre, testTirTableauPlein, testTirDepuisUneVoitureQuiRoule
 * Indices   : docs/indices/bloc-G.md (partie 1), à ouvrir niveau par niveau
 * ============================================================================================================== */
void tirerPeinture(Partie *pPartie) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
}

/* ===== TODO(etudiant) — Bloc G — Partie 4 : Repeindre ========================================================
 * But       : peindreVehicule : effet d'une boule sur le véhicule j, selon son rôle :
 *               police -> aveuglée (etourdi = DUREE_ETOURDI) ; +1 étoile, seulement si elle n'était pas déjà aveuglée ;
 *               trafic -> l'automobiliste s'arrête 1,5 seconde (attente) et la voiture change de couleur ;
 *               autre (garée...) -> elle change de couleur. Couleur suivante : (couleur + 1) modulo NB_COULEURS_VEHICULE.
 *             verifierGaragePeinture : si le héros est EN VOITURE sur une case CASE_GARAGE et qu'il a des étoiles : s'il a
 *             PRIX_PEINTURE $, il paie, ses étoiles tombent à 0 (compteur de baisse aussi), sa voiture change de couleur
 *             (au hasard, mais différente) et est réparée (degats = 0) ; sinon, un message rappelle le prix (seulement si
 *             aucun message n'est déjà affiché).
 * Reçoit    : pPartie (modifiée), l'indice j du véhicule.
 * Renvoie   : rien.
 * Exemples  : police non aveuglée, 0 étoile -> etourdi = DUREE_ETOURDI, 1 étoile ; repeinte aussitôt -> toujours 1 étoile
 *             voiture du trafic de couleur NB_COULEURS_VEHICULE - 1 -> couleur 0
 *             au garage avec 500 $ et 3 étoiles -> 500 - PRIX_PEINTURE $, 0 étoile
 * Pistes    : Un switch sur le rôle. Couleur différente au hasard : (couleur + hasardEntre(1, NB - 1)) % NB ?
 * Tests     : tests/test_peinture.c -> testLaPoliceEstAveuglee, testLAutomobilisteSArrete, testGarageDePeinture
 * Indices   : docs/indices/bloc-G.md (partie 4), à ouvrir niveau par niveau
 * ============================================================================================================== */
void peindreVehicule(Partie *pPartie, int j) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) j;
}

/* ===== TODO(etudiant) — Bloc G — Partie 2 : La boule vole ====================================================
 * But       : Faire avancer une boule active d'une image (selon vx, vy) ; sa durée diminue. Elle disparaît (actif = 0)
 *             quand sa durée arrive à 0 ou quand elle se trouve sur une case non praticable (un mur, l'eau...).
 *             Une boule inactive ne bouge pas.
 * Reçoit    : pBoule (modifiée), la carte (non modifiée).
 * Renvoie   : rien.
 * Exemples  : boule en (100, 100), vitesse (3, -2), durée 10 -> (103, 98), durée 9
 *             durée 1 -> elle retombe (inactive) ; elle entre dans un immeuble -> inactive
 * Pistes    : estPraticable et typeDeCaseAuPixel (bloc B) disent si un point est dans un mur.
 * Tests     : tests/test_peinture.c -> testLaBouleAvance, testLaBouleRetombe, testLaBouleSEcraseSurUnMur, testUneBouleInactiveNeBougePas
 * Indices   : docs/indices/bloc-G.md (partie 2), à ouvrir niveau par niveau
 * ============================================================================================================== */
void deplacerProjectile(Projectile *pBoule, const Carte *pCarte) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pBoule;
    (void) pCarte;
}

/* ===== TODO(etudiant) — Bloc G — Partie 3 : Splash ! =========================================================
 * But       : Si la boule touche un véhicule actif (sauf celui du héros) — distanceAuVehicule < 4 —, appeler
 *             peindreVehicule (partie 4) et la boule disparaît. Sinon, si elle touche un passant actif — à moins de
 *             16 pixels —, il est éclaboussé : PIETON_ETOURDI pendant DUREE_ETOURDI images, couleur COULEUR_PEINTURE,
 *             et la boule disparaît. Une boule ne touche qu'UNE cible.
 * Reçoit    : pPartie (modifiée), pBoule (modifiée).
 * Renvoie   : rien.
 * Exemples  : boule sur la carrosserie d'une voiture garée -> peindreVehicule, boule inactive
 *             boule sur la voiture du héros -> rien
 *             boule à 5 pixels d'un passant -> il voit des étoiles, couleur COULEUR_PEINTURE
 * Pistes    : Comment arrêter les deux boucles dès que la boule est inactive ? (une condition en plus dans le for)
 * Tests     : tests/test_peinture.c -> testLaBouleEclabousseUnPassant, testLaBouleToucheUnVehicule, testPasDeCibleRienNeSePasse
 * Indices   : docs/indices/bloc-G.md (partie 3), à ouvrir niveau par niveau
 * ============================================================================================================== */
void toucherCible(Partie *pPartie, Projectile *pBoule) {
    /* Les lignes (void) évitent l'avertissement « paramètre inutilisé » : effacez-les quand vous codez. */
    (void) pPartie;
    (void) pBoule;
}

void mettreAJourProjectiles(Partie *pPartie) {
    int i;

    for (i = 0; i < NB_MAX_PROJECTILES; i++) {
        deplacerProjectile(&pPartie->projectiles[i], &pPartie->carte);
        if (pPartie->projectiles[i].actif) {
            toucherCible(pPartie, &pPartie->projectiles[i]);
        }
    }
}

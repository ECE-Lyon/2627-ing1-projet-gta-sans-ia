# Le moteur (partie graphique Allegro)

> Ce dossier est écrit par l'enseignant. Vous n'avez pas à le modifier, mais vous devez savoir le **lire** :
> on peut vous demander à l'oral ce que fait une ligne du moteur.

## Comment tourne le jeu

```mermaid
flowchart TD
    M["main.c<br/>srand, initialiserJeu"] --> MP["menuPrincipal<br/>(boucle d'événements)"]
    MP -- "touche 1" --> NP["nouvellePartie<br/>malloc + initialiserPartie()"]
    MP -- "touche 2" --> JP
    NP --> JP["jouerPartie<br/>(boucle d'événements)"]
    JP -- "touche Échap" --> MP
    JP -- "touche Espace" --> P["mettreEnPause"] --> JP
    MP -- "Échap ou fermeture" --> F["libererMemoireJeu<br/>fin du programme"]
```

Dans `jouerPartie`, chaque type d'événement Allegro est traité par un `switch` :

| Événement | Ce que fait le moteur |
|---|---|
| `ALLEGRO_EVENT_KEY_DOWN` / `KEY_UP` | Met à jour la structure `Entrees` (flèches, E, F). |
| `ALLEGRO_EVENT_TIMER` (60 fois par seconde) | 1. appelle **votre** `mettreAJourPartie(partie, entrees)` ; 2. dessine la partie. |
| `ALLEGRO_EVENT_DISPLAY_CLOSE` | Quitte le jeu. |

## Les fichiers

| Fichier | Rôle | Fonctions principales |
|---|---|---|
| `jeu.h` / `jeu.c` | Initialisation d'Allegro, fenêtre, minuteur, polices bitmap, mini-carte ; pause. | `initialiserJeu`, `libererMemoireJeu`, `mettreEnPause` |
| `menuPrincipal.h` / `.c` | Le menu (coucher de soleil, commandes, meilleurs scores). | `menuPrincipal`, `toucheEnfonceeDansMenuPrincipal`, `dessinerMenuPrincipal` |
| `boucleDePartie.h` / `.c` | La boucle de jeu : clavier (flèches, E, F) → logique → dessin ; fin de partie et scores. | `nouvellePartie`, `jouerPartie` |
| `affichage.h` / `.c` | Le dessin : ville (images PNG), feux, véhicules et personnages tournés (`al_draw_rotated_bitmap`), objectifs, flèche, HUD, mini-carte, écrans de pause et de fin. | `dessinerScene`, `dessinerPartie`, `dessinerPause`, `dessinerFinDePartie`, `creerMiniCarte` |
| `sprites.h` / `.c` | Charge et libère toutes les images de `assets/images/` (structure `Sprites`). Les images « teinte » sont grises : `al_draw_tinted_rotated_bitmap` les colore. | `chargerSprites`, `libererSprites` |

## La caméra en une phrase

La caméra suit le héros **et tourne avec lui** : on dessine la ville en pixels du monde à travers une transformation Allegro (`transformationCamera`) qui décale la caméra à l'origine, tourne de `-cameraAngle - PI/2` (le regard du héros vers le haut), puis place le tout au point d'ancrage de l'écran. Seules les cases à moins de 13 cases de la caméra sont dessinées. Le HUD est dessiné ensuite, sans transformation.

## Compatibilité

Allegro 5.2.11.3 est téléchargé et compilé par `CMakeLists.txt`, avec seulement les modules `allegro`, `allegro_font`, `allegro_primitives` et `allegro_image` : ils n'ont besoin d'aucune autre bibliothèque. Les polices sont donc des **images** (`assets/polices/bangers-*.png`), chargées par `chargerPolice` (`jeu.c`), et non des fichiers TTF.

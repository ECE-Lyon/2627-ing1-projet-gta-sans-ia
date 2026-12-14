# Le moteur (partie graphique Allegro)

> [!IMPORTANT]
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
<<<<<<< HEAD
| `jeu.h` / `jeu.c` | Initialisation d'Allegro, fenêtre, minuteur, polices (TTF), mini-carte ; pause. | `initialiserJeu`, `libererMemoireJeu`, `mettreEnPause` |
| `menuPrincipal.h` / `.c` | Le menu (coucher de soleil, commandes, meilleurs scores). | `menuPrincipal`, `toucheEnfonceeDansMenuPrincipal`, `dessinerMenuPrincipal` |
| `boucleDePartie.h` / `.c` | La boucle de jeu : clavier (flèches, E, F) → logique → dessin ; fin de partie et scores. | `nouvellePartie`, `jouerPartie` |
| `affichage.h` / `.c` | Le dessin : ville (images PNG), feux, véhicules et personnages tournés (`al_draw_rotated_bitmap`), objectifs, flèche, HUD, mini-carte, écrans de pause et de fin. | `dessinerScene`, `dessinerPartie`, `dessinerPause`, `dessinerFinDePartie`, `creerMiniCarte` |
| `sprites.h` / `.c` | Charge et libère toutes les images de `assets/images/` (structure `Sprites`). Les images « teinte » sont grises : `al_draw_tinted_rotated_bitmap` les colore. | `chargerSprites`, `libererSprites` |

## La caméra en une phrase

La caméra suit le héros **et tourne avec lui** : on dessine la ville en pixels du monde à travers une transformation Allegro (`transformationCamera`) qui décale la caméra à l'origine, tourne de `-cameraAngle - PI/2` (le regard du héros vers le haut), puis place le tout au point d'ancrage de l'écran. Seules les cases à moins de 13 cases de la caméra sont dessinées. Le HUD est dessiné ensuite, sans transformation.
=======
| `jeu.h` / `jeu.c` | Initialisation d'Allegro, fenêtre, minuteur, polices ; pause. | `initialiserJeu`, `libererMemoireJeu`, `mettreEnPause` |
| `menuPrincipal.h` / `.c` | Le menu de départ. | `menuPrincipal`, `toucheEnfonceeDansMenuPrincipal`, `dessinerMenuPrincipal` |
| `boucleDePartie.h` / `.c` | La boucle de jeu : clavier → logique → dessin. | `nouvellePartie`, `jouerPartie` |
| `affichage.h` / `.c` | Le dessin de la ville (images posées case par case, vues par la caméra qui tourne), des monuments et de leurs noms, de l'affichage à l'écran (HUD : quartier, mini-carte) et de l'écran de pause (plan de Lyon). | `dessinerScene`, `dessinerPartie`, `dessinerPause`, `creerPlan` |
| `lieux.h` / `.c` | **Écrit par `assets/carte/generer_carte.py`** : les 18 monuments de Lyon (image, nom, position) et les quartiers. | `monument`, `nomDuQuartier` |
| `sprites.h` / `.c` | Charge et libère toutes les images de `assets/images/` (structure `Sprites`). Les images « teinte » sont en gris : le moteur les colore avec `al_draw_tinted_rotated_bitmap`. | `chargerSprites`, `libererSprites` |

## La caméra en une phrase

La caméra regarde le point `(cameraX, cameraY)` de la ville, et la direction `cameraAngle` s'affiche **vers le haut de l'écran** : c'est la ville qui tourne. Pour cela, `dessinerScene` dessine la ville en pixels du monde à travers une **transformation** Allegro : décaler la caméra à l'origine (`al_translate_transform`), tourner de `-cameraAngle - PI/2` (`al_rotate_transform`), puis placer le tout au point d'ancrage de l'écran, un peu sous le centre. La ville fait 220 x 240 cases : seules les cases à moins de 13 cases de la caméra sont dessinées. La mini-carte et le plan de la pause, eux, restent orientés au nord : ils réduisent `pJeu->miniCarte`, une image d'un pixel par case fabriquée une fois au démarrage par `creerPlan`. Le HUD est dessiné ensuite, sans transformation (`al_identity_transform`).
>>>>>>> main

## Compatibilité

Allegro 5.2.11.3 est téléchargé et compilé par `CMakeLists.txt`, avec seulement les modules `allegro`, `allegro_font`, `allegro_ttf`, `allegro_primitives` et `allegro_image`. Les bibliothèques dont ils ont besoin (FreeType pour les polices, et libpng pour les images sur Mac et Windows) sont compilées par `CMakeLists.txt`. La police du jeu est `assets/polices/Bangers-Regular.ttf`, chargée en 4 tailles par `chargerPolice` (`jeu.c`).

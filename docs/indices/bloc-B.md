# Indices — bloc B : Le héros à pied (semaine 1)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Avancer et reculer

Fonctions : `deplacerJoueurAPied` — fichier `logique/joueur.c` — tests : `testAvancerDansLaDirectionDuRegard, testReculerDeuxFoisMoinsVite, testAvancerEnDiagonale, testNeTraversePasLesBatiments`

<details><summary>Indice 1 — une question pour démarrer</summary>

Sur le cercle trigonométrique, le point d'angle a a pour coordonnées (cos a, sin a). Si le héros avance de v pixels dans la direction a, de combien bouge-t-il en x ? en y ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Tourner (appel). 2. Choisir la vitesse avec un `if / else if`. 3. dx = cos(angle) × vitesse, dy = sin(angle) × vitesse (`cosf`, `sinf`). 4. Appeler la partie 3 et garder sa réponse dans une variable. 5. Animer avec cette variable.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue : un robot qui roule à 2 m/s en regardant à 30° parcourt, chaque seconde, 2 × cos(30°) mètres vers l'est et 2 × sin(30°) mètres vers le nord. Ici, l'angle est déjà en radians et l'axe y descend : il n'y a rien à convertir, ni de signe à changer.

</details>


## Partie 2 — Les cases où l'on peut marcher

Fonctions : `typeDeCaseAuPixel`, `estPraticable` — fichier `logique/carte.c` — tests : `testCasesPraticables, testPlacesRailsEtGarages, testTypeDeCaseAuPixel`

<details><summary>Indice 1 — une question pour démarrer</summary>

Le pixel (x, y) : x est la position horizontale. Une colonne, est-ce une position horizontale ou verticale ? Pour `estPraticable`, faites la liste des types de cases de `carte.h` en deux colonnes : « on passe », « on ne passe pas ».

</details>

<details><summary>Indice 2 — la démarche</summary>

`typeDeCaseAuPixel` : convertir x en colonne et y en ligne (`pixelVersCase`, bloc A), puis demander le type à `typeDeCase`, qui renvoie déjà `CASE_INCONNUE` hors de la carte. `estPraticable` : un `switch` ; les types praticables se suivent et partagent `return 1;`, et `default` renvoie 0.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue sur un autre problème : un `switch` sur un jour de la semaine (1 à 7) qui renvoie 1 pour les jours d'école : `case 1: case 2: case 4: case 5: return 1;` puis `default: return 0;`. Faites de même avec les types de cases praticables.

</details>


## Partie 3 — Ne pas traverser les murs

Fonctions : `zoneLibre`, `avancerSansTraverserLesMurs` — fichier `logique/carte.c, logique/joueur.c` — tests : `testZoneLibreAuBordDUnImmeuble, testBloqueContreUnMurDeFace, testGlisseLeLongDuMur`

<details><summary>Indice 1 — une question pour démarrer</summary>

Dessinez un petit carré posé à cheval sur 4 cases. Quels points du carré faut-il vérifier ? Puis dessinez le héros qui avance en biais vers un mur horizontal : que voudrait le joueur qu'il se passe ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`zoneLibre` : calculer les 4 coins (x ± demiCote, y ± demiCote), demander le type de la case sous chacun (`typeDeCaseAuPixel`), et renvoyer 1 seulement si les 4 sont praticables. `avancerSansTraverserLesMurs` : si dx n'est pas nul et que la zone décalée de dx (seulement) est libre, appliquer dx ; puis pareil pour dy, depuis la NOUVELLE position.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

`zoneLibre` en une seule expression : estPraticable(type au coin haut-gauche) ET ... ET estPraticable(type au coin bas-droit) ; le coin haut-gauche est en (x - demiCote, y - demiCote). Avancer : aBouge ← 0 ; si dx ≠ 0 ET zoneLibre(carte, x + dx, y, TAILLE_HEROS / 2), alors x ← x + dx et aBouge ← 1 ; si dy ≠ 0 ET zoneLibre(carte, x, y + dy, TAILLE_HEROS / 2), alors y ← y + dy et aBouge ← 1 ; renvoyer aBouge.

</details>


## Partie 4 — La caméra qui tourne

Fonctions : `mettreAJourCamera` — fichier `logique/joueur.c` — tests : `testCameraSurLaCible, testCameraTourneEnDouceur, testCameraPrendLePlusCourtChemin`

<details><summary>Indice 1 — une question pour démarrer</summary>

Calculez à la main `differenceAngles(3.0f, -3.0f)` en relisant votre code (ou celui de votre coéquipier) dans `outils.c`. Comparez avec `-3.0 - 3.0`.

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Copier la position de la cible dans la caméra (avec `*`). 2. Ajouter à l'angle de la caméra une fraction (`LISSAGE_CAMERA`) de l'écart le plus court. 3. Ramener l'angle entre -π et π.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue : un radiateur qui, chaque minute, rattrape 12 % de l'écart entre la température de la pièce et la consigne. Ici : angle ← angle + écart × 0,12, où écart = differenceAngles(angle, cible). Pour ramener un angle entre -π et π, `differenceAngles(0, angle)` fait l'affaire.

</details>


## Partie 5 — Tourner et s'animer

Fonctions : `tournerJoueur`, `animerJoueur` — fichier `logique/joueur.c` — tests : `testTourner, testAngleResteEntreMoinsPiEtPi, testAnimation`

<details><summary>Indice 1 — une question pour démarrer</summary>

`droite` et `gauche` valent 0 ou 1. Que vaut `droite - gauche` ? Et pour l'animation : que vaut `(3 + 1) % 4` ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Tourner : ajouter `(droite - gauche) × ROTATION_PIETON` à l'angle, puis le ramener entre -π et π (`differenceAngles`). Animer : si immobile, tout remettre à zéro ; sinon, augmenter le compteur et, quand il atteint `IMAGES_PAR_PAS`, le remettre à 0 et passer à l'image suivante modulo 4.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue : une horloge dont l'aiguille des minutes avance d'un cran toutes les 60 secondes. Le compteur de secondes augmente à chaque appel ; à 60, il repart à 0 et les minutes passent à (minutes + 1) modulo 60. Ici : 60 devient `IMAGES_PAR_PAS`, et modulo 60 devient modulo 4.

</details>


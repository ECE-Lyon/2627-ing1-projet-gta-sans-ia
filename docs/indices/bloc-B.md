# Indices — bloc B : Le héros à pied (étape 1)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Avancer et reculer

Fonctions : `deplacerJoueurAPied` — fichier `logique/joueur.c` — tests : `testAvancerDansLaDirectionDuRegard, testReculerDeuxFoisMoinsVite, testAvancerEnDiagonale, testGlisseLeLongDuMur`

<details><summary>Indice 1 — une question pour démarrer</summary>

Sur le cercle trigonométrique, le point d'angle a a pour coordonnées (cos a, sin a). Si le héros avance de v pixels dans la direction a, de combien bouge-t-il en x ? en y ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Tourner (appel). 2. Choisir la vitesse : `VITESSE_PIETON` si haut, `-VITESSE_PIETON / 2` si bas, 0 sinon. 3. Calculer dx et dy avec `cosf` et `sinf`. 4. Si la position décalée de dx (seulement) est libre, appliquer dx. 5. Pareil pour dy. 6. Animer.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Détail des étapes 4 et 5 : si dx est non nul ET zoneLibre(carte, x + dx, y, demi-côté) vaut 1, alors x augmente de dx et on retient « a bougé ». Puis, avec le NOUVEAU x : si dy est non nul ET zoneLibre(carte, x, y + dy, demi-côté), alors y augmente de dy et « a bougé ». C'est ce qui permet de glisser le long d'un mur.

</details>


## Partie 2 — Ne pas traverser les murs

Fonctions : `estPraticable`, `zoneLibre` — fichier `logique/carte.c` — tests : `testCasesPraticables, testZoneLibreAuBordDUnImmeuble, testNeTraversePasLesBatiments`

<details><summary>Indice 1 — une question pour démarrer</summary>

Un `switch` sur le type de case convient bien à `estPraticable`. Pour `zoneLibre` : dessinez un petit carré posé à cheval sur 4 cases. Quels points du carré faut-il vérifier ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`estPraticable` : plusieurs `case` qui se suivent sans `break` peuvent partager le même `return 1;`, et `default` renvoie 0. `zoneLibre` : calculer les 4 coins (x ± demiCote, y ± demiCote), demander le type de la case sous chacun (`typeDeCaseAuPixel`), et renvoyer 1 seulement si les 4 sont praticables.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

`zoneLibre` en une seule expression : estPraticable(type au coin haut-gauche) ET estPraticable(type au coin haut-droit) ET estPraticable(type au coin bas-gauche) ET estPraticable(type au coin bas-droit). Le coin haut-gauche est en (x - demiCote, y - demiCote).

</details>


## Partie 3 — La caméra qui tourne

Fonctions : `mettreAJourCamera` — fichier `logique/joueur.c` — tests : `testCameraSurLaCible, testCameraTourneEnDouceur, testCameraPrendLePlusCourtChemin`

<details><summary>Indice 1 — une question pour démarrer</summary>

Calculez à la main `differenceAngles(3.0f, -3.0f)` en lisant son code dans `outils.c`. Comparez avec `-3.0 - 3.0`.

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Copier la position de la cible dans la caméra (avec `*`). 2. Ajouter à l'angle de la caméra une fraction (`LISSAGE_CAMERA`) de l'écart le plus court. 3. Ramener l'angle entre -π et π.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue : un radiateur qui, chaque minute, rattrape 12 % de l'écart entre la température de la pièce et la consigne. Ici : angle ← angle + écart × 0,12, où écart = differenceAngles(angle, cible). Pour ramener un angle entre -π et π, `differenceAngles(0, angle)` fait l'affaire.

</details>


## Partie 4 — Tourner et s'animer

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


# Indices — bloc A : La boîte à outils (étape 1)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Bornes et intervalles

Fonctions : `borner`, `bornerReel`, `estDansIntervalle` — fichier `logique/outils.c` — tests : `testBornerValeurDansIntervalle, testBornerValeurTropGrande, testBornerValeurTropPetite, testEstDansIntervalleBornesIncluses`

<details><summary>Indice 1 — une question pour démarrer</summary>

Dessinez une droite graduée avec `min` et `max`. Où peut se trouver `valeur` ? Combien de zones voyez-vous ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Trois cas pour `borner` : trop petite → on renvoie `min` ; trop grande → `max` ; sinon la valeur elle-même. `estDansIntervalle` : deux conditions reliées par « et ».

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Algorithme : si valeur < min, renvoyer min ; sinon, si valeur > max, renvoyer max ; sinon renvoyer valeur. Pour `estDansIntervalle`, renvoyez directement la condition « valeur ≥ min et valeur ≤ max » : en C, une condition vaut déjà 1 ou 0, inutile d'écrire un `if`.

</details>


## Partie 2 — Pixels et cases

Fonctions : `pixelVersCase`, `caseVersPixel`, `centreDeCase` — fichier `logique/outils.c` — tests : `testPixelVersCase, testPixelVersCaseNegatif, testCaseVersPixelEtCentre`

<details><summary>Indice 1 — une question pour démarrer</summary>

Une case = 64 pixels. Le pixel 130 : combien de cases entières y a-t-il avant lui ? Et pour le pixel -1 ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`pixelVersCase` : diviser par `TAILLE_CASE`, puis arrondir **vers le bas** (pas vers zéro). `caseVersPixel` : l'opération inverse. `centreDeCase` : le bord + une demi-case (attention à la division entière).

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

`floorf` (de `math.h`) arrondit vers le bas : `floorf(-0.02f)` vaut -1, alors que `(int) -0.02f` vaut 0. Divisez le pixel par `TAILLE_CASE`, appliquez `floorf`, puis convertissez en `int`. Exemple analogue : convertir des minutes en heures entières écoulées, avec 60 minutes par heure (-1 minute, c'est « l'heure -1 », pas l'heure 0).

</details>


## Partie 3 — Distances et rectangles

Fonctions : `distance`, `rectanglesSeChevauchent` — fichier `logique/outils.c` — tests : `testDistance, testRectanglesSeChevauchent`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pour la distance : Pythagore. Pour les rectangles : dessinez deux rectangles qui ne se touchent pas. Combien de façons y a-t-il de ne pas se toucher ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`distance` : calculer l'écart en x et l'écart en y, puis la racine de la somme de leurs carrés. Rectangles : ils ne se chevauchent PAS si l'un est entièrement à gauche, à droite, au-dessus ou au-dessous de l'autre ; dans tous les autres cas, ils se chevauchent.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Rectangles : si le bord droit du premier (x + largeur) est à gauche du bord gauche du second (ou au même endroit), renvoyer 0 ; idem en échangeant les deux rectangles ; puis la même chose avec y et hauteur ; si aucun de ces 4 cas n'arrive, renvoyer 1. `sqrtf` calcule une racine carrée de `float` (`math.h`).

</details>


## Partie 4 — Le hasard

Fonctions : `hasardEntre`, `hasardPourcentage` — fichier `logique/outils.c` — tests : `testHasardEntreResteDansLesBornes, testHasardEntreCasParticuliers, testHasardPourcentage`

<details><summary>Indice 1 — une question pour démarrer</summary>

`rand() % 6` donne un nombre entre 0 et 5. Comment obtenir un nombre entre 1 et 6 ? Et entre 10 et 15 ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Si b < a, échanger a et b. Compter les valeurs possibles (b - a + 1), tirer un nombre entre 0 et ce nombre - 1, puis décaler de a. Pour le pourcentage : tirer un nombre entre 0 et 99 et le comparer à p.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Échange de deux variables : une variable temporaire reçoit a, a reçoit b, b reçoit la temporaire. Ensuite renvoyer a + (rand() modulo (b - a + 1)). Pour `hasardPourcentage(p)` : renvoyer la condition « rand() modulo 100 est strictement plus petit que p » (vraie dans p cas sur 100).

</details>


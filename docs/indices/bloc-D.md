# Indices — bloc D : Une ville vivante (semaine 2)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Le trafic apparaît

Fonctions : `apparitionVehiculeTrafic` — fichier `logique/trafic.c` — tests : `testApparitionSurUneVoie, testPasDeTraficSansPlace, testModelesDuTraficAuHasard`

<details><summary>Indice 1 — une question pour démarrer</summary>

Avec un dé à 100 faces, comment décider « berline » dans 60 cas sur 100, « camionnette » dans 25 cas et « sport » dans 15 cas ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Trouver une case libre du tableau (sinon -1). 2. Répéter au plus 50 fois : tirer une ligne et une colonne ; passer à l'essai suivant (`continue`) si ce n'est pas une voie, si c'est trop près du héros ou d'un autre véhicule. 3. Sinon : tirer le modèle et la couleur, initialiser le véhicule, renvoyer son indice. 4. Après 50 échecs : -1.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Tirage du modèle : n ← hasardEntre(1, 100) ; si n ≤ 60 berline, sinon si n ≤ 85 camionnette, sinon sport. « Trop près d'un autre véhicule » : trouverVehiculeLePlusProche(..., 2,5 × TAILLE_CASE) renvoie autre chose que -1. Après `initialiserVehicule(..., ROLE_TRAFIC, x, y, angleDeDirection(voie))`, régler aussi `direction` et `couleur`.

</details>


## Partie 2 — Voies et carrefours

Fonctions : `voieDeLaCase`, `choisirDirectionTrafic` — fichier `logique/trafic.c` — tests : `testSensDeCirculation, testVirageAGaucheSeulementDepuisLaBonneCase, testChoixTouJoursAutorise`

<details><summary>Indice 1 — une question pour démarrer</summary>

Dessinez une route horizontale de 2 cases de haut, puis une route verticale qui la croise. Pour chaque case, regardez ses voisines (haut, bas, gauche, droite) : qu'est-ce qui distingue la rangée du haut, celle du bas, et le carrefour ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`voieDeLaCase` : pas une route → `VOIE_AUCUNE` ; puis 4 tests, un par sens (ex. ouest : pas de route en haut, route en bas, et PAS de route 2 cases plus bas) ; sinon carrefour. `choisirDirectionTrafic` : remplir un petit tableau de candidats (tout droit, droite, gauche, chacun s'il est autorisé), puis en tirer un au hasard.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Candidats : nb ← 0 ; si toutDroitPossible(...) : candidats[nb] ← direction, nb ← nb + 1 ; si pas dejaTourne et sortieCorrecte(..., (direction + 1) % 4) : ajouter la droite ; idem pour la gauche, (direction + 3) % 4. Si nb vaut 0 (impasse) : renvoyer le demi-tour, (direction + 2) % 4. Sinon : renvoyer candidats[hasardEntre(0, nb - 1)]. Exemple analogue : tirer au sort un plat parmi ceux du menu qui sont encore disponibles.

</details>


## Partie 3 — Les feux tricolores

Fonctions : `couleurFeu`, `doitSArreterAuFeu` — fichier `logique/trafic.c` — tests : `testCycleDesFeux, testArretAuFeuRouge, testFeuDeLAutreAxe, testPasDArretHorsDuBord`

<details><summary>Indice 1 — une question pour démarrer</summary>

Combien d'images dans une seconde ? Si nbImages vaut 30 × 13 = 390, à quelle seconde du cycle de 12 s est-on ? Pour l'arrêt : dessinez un carrefour et une voiture qui arrive. Sur quelle case doit-elle s'arrêter ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Feux : seconde = (nbImages / IMAGES_PAR_SECONDE) % DUREE_CYCLE_FEUX, puis deux séries de comparaisons (axe horizontal ou non). Arrêt : trois tests dans l'ordre, chacun avec un `return 0;` s'il n'est pas rempli (ma case est un carrefour ? la suivante n'en est pas un ?), puis le feu de mon axe.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Feux, axe horizontal : si seconde < 5 → vert, sinon si seconde = 5 → orange, sinon rouge. Axe vertical : si seconde < 6 → rouge, sinon si seconde < 11 → vert, sinon orange. Arrêt : axeHorizontal ← (direction = VOIE_EST ou direction = VOIE_OUEST) ; case suivante = (ligne + deltaLigne(direction), colonne + deltaColonne(direction)) ; renvoyer « couleurFeu(nbImages, axeHorizontal) différent de FEU_VERT ».

</details>


## Partie 4 — Les passants

Fonctions : `flanerPieton`, `fuirPieton` — fichier `logique/pieton.c` — tests : `testLesPassantsRestentSurLesTrottoirs, testUnPassantFuitLaVoitureDuHeros, testFuiteContreUnMur`

<details><summary>Indice 1 — une question pour démarrer</summary>

Quelles informations faut-il connaître pour décider si le passant peut faire son pas : où il est, où il serait après le pas, et quoi d'autre ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Flâner : calculer la position suivante ; « possible » si la zone y est libre ET (il n'est pas sur un trottoir OU la position suivante est aussi sur un trottoir) ; diminuer le compteur ; si possible et compteur > 0 : avancer ; sinon : nouvelle direction et nouveau compteur. Fuir : même idée avec cos/sin de `angleFuite`.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Flâner : nx ← x + deltaColonne(direction) × VITESSE_FLANE, ny ← y + deltaLigne(direction) × VITESSE_FLANE. « Sur un trottoir » = le type de la case est CASE_TROTTOIR ou CASE_CABINE (pour ici et pour là-bas). Nouveau compteur : hasardEntre(IMAGES_PAR_SECONDE, 3 × IMAGES_PAR_SECONDE). Fuir : si zoneLibre au point suivant, avancer, sinon angleFuite += π/2 ; compteur - 1 ; si compteur ≤ 0 : état PIETON_FLANE et nouveau compteur.

</details>


## Partie 5 — Garder ses distances

Fonctions : `obstacleDevant`, `tropLoinDuHeros` — fichier `logique/trafic.c` — tests : `testObstacleDevant, testTropLoinDuHeros, testTropLoinEnDiagonale, testLeTraficRouleCorrectement`

<details><summary>Indice 1 — une question pour démarrer</summary>

Un point est « devant » une voiture tournée vers l'est si son écart en x est positif. Et si la voiture regarde vers le sud ? Pour la distance : le piège est de comparer l'écart en x et l'écart en y séparément.

</details>

<details><summary>Indice 2 — la démarche</summary>

Obstacle : pour le héros à pied, puis pour chaque autre voiture active, calculer dx, dy, puis « devant » = dx × cos + dy × sin et « côté » = |dx × sin - dy × cos| ; obstacle si 0 < devant < 1,6 case et côté < 0,45 case. Trop loin : une seule comparaison entre `distance` (bloc A) et RAYON_VIE × TAILLE_CASE.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Obstacle : parcourir les voitures en sautant le véhicule lui-même (j = indice) et les inactives ; tester aussi le héros, seulement si joueur.indiceVehicule vaut -1 (on peut traiter le héros avant la boucle, ou comme un « véhicule numéro -1 » au premier tour). Exemple analogue pour « devant / côté » : sur un terrain de foot, un joueur qui court vers le but adverse ; le ballon est-il devant lui, et à quelle distance de sa trajectoire ?

</details>


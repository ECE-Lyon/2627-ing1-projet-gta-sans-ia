# Indices — bloc G : Le pistolet à peinture (étape 4)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Tirer

Fonctions : `tirerPeinture` — fichier `logique/peinture.c` — tests : `testTirDevantLeHeros, testTirDansUneCaseLibre, testTirTableauPlein, testTirDepuisUneVoitureQuiRoule`

<details><summary>Indice 1 — une question pour démarrer</summary>

Comment avez-vous trouvé une case libre dans les blocs précédents (regardez `emplacementVehiculeLibre`) ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Calculer le point de départ et la vitesse (à pied ou en voiture). 2. Parcourir les projectiles ; au premier inactif : remplir tous ses champs, régler compteurTir, et quitter la fonction.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Remplir la boule i : actif ← 1 ; x ← joueur.x + cos(angle) × départ ; y ← joueur.y + sin(angle) × départ ; vx ← cos(angle) × (VITESSE_PROJECTILE + vitesse de la voiture si > 0, sinon 0) ; vy idem avec sin ; duree ← DUREE_PROJECTILE ; puis `return`.

</details>


## Partie 2 — La boule vole

Fonctions : `deplacerProjectile` — fichier `logique/peinture.c` — tests : `testLaBouleAvance, testLaBouleRetombe, testLaBouleSEcraseSurUnMur, testUneBouleInactiveNeBougePas`

<details><summary>Indice 1 — une question pour démarrer</summary>

Une boule de peinture, c'est comme un tout petit véhicule sans volant ni frein. Qu'est-ce qui la fait disparaître ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Si la boule est inactive, quitter. Sinon : ajouter la vitesse à la position, retirer 1 à la durée, puis désactiver si la durée est épuisée OU si la case est un obstacle.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Condition de disparition : duree ≤ 0 OU non estPraticable(typeDeCaseAuPixel(carte, x, y)). Testez-la APRÈS avoir avancé : la boule doit s'écraser dès qu'elle entre dans le mur.

</details>


## Partie 3 — Splash !

Fonctions : `toucherCible` — fichier `logique/peinture.c` — tests : `testLaBouleEclabousseUnPassant, testLaBouleToucheUnVehicule, testPasDeCibleRienNeSePasse`

<details><summary>Indice 1 — une question pour démarrer</summary>

Quelles sont les cibles possibles ? Lesquelles faut-il ignorer ? Que se passe-t-il si la boule est à la fois près d'une voiture et d'un passant ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Deux boucles : d'abord les véhicules, puis les passants. Chaque boucle s'arrête dès que la boule devient inactive (condition `&& pBoule->actif` dans le `for`).

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Véhicule j touché : actif, j différent de joueur.indiceVehicule, et distanceAuVehicule(&vehicules[j], x, y) < 4 → peindreVehicule(partie, j) et boule inactive. Passant j : actif et distance(boule, passant) < 16 → état, compteur, couleur, boule inactive.

</details>


## Partie 4 — Repeindre

Fonctions : `peindreVehicule`, `verifierGaragePeinture` — fichier `logique/peinture.c, logique/police.c` — tests : `testLaPoliceEstAveuglee, testLAutomobilisteSArrete, testGarageDePeinture`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pourquoi tirer sur une police déjà aveuglée ne doit-il pas rapporter d'étoile ? Pour la couleur : pourquoi « + hasardEntre(1, NB - 1) » donne-t-il toujours une couleur différente ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`peindreVehicule` : `switch` sur le rôle, trois cas. `verifierGaragePeinture` : d'abord toutes les raisons de ne rien faire (pas en voiture, pas d'étoile, pas sur un garage) avec un `return`, puis un `if` sur l'argent.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Police : si etourdi vaut 0, ajouterEtoiles(&recherche, 1) ; puis etourdi ← DUREE_ETOURDI (dans cet ordre !). Garage : type de la case sous la voiture = typeDeCaseAuPixel(carte, voiture->x, voiture->y). Message du prix : seulement si dureeMessage vaut 0, sinon le message clignoterait à chaque image.

</details>


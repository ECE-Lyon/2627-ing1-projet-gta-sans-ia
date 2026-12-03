# Indices — bloc G : Le pistolet à peinture (semaine 4)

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

Fonctions : `peindreVehicule` — fichier `logique/peinture.c` — tests : `testLaPoliceEstAveuglee, testLAutomobilisteSArrete, testLaPoliceAveugleeUneDeuxiemeFois`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pourquoi tirer sur une police déjà aveuglée ne doit-il pas rapporter d'étoile ? Comment savoir si elle l'est déjà ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Un `switch` sur le rôle, trois cas : `ROLE_POLICE`, `ROLE_TRAFIC`, et `default` pour les autres. Le changement de couleur est le même dans les deux derniers cas.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Police : si etourdi vaut 0, ajouterEtoiles(&recherche, 1) ; puis etourdi ← DUREE_ETOURDI (dans cet ordre !). Trafic : attente ← IMAGES_PAR_SECONDE × 3 / 2. Couleur : couleur ← (couleur + 1) % NB_COULEURS_VEHICULE. Exemple analogue : les jours de la semaine numérotés de 0 à 6 ; le lendemain du jour 6 est (6 + 1) % 7 = 0.

</details>


## Partie 5 — Le garage de peinture

Fonctions : `verifierGaragePeinture` — fichier `logique/police.c` — tests : `testGarageRepeintLaVoiture, testGarageSansAssezDArgent, testGarageNeFaitPasPayerDeuxFois, testPasDeGarageAPied`

<details><summary>Indice 1 — une question pour démarrer</summary>

Quelles sont les trois situations où le garage ne fait rien ? Pourquoi « + hasardEntre(1, NB - 1) » donne-t-il toujours une couleur différente ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Le véhicule du héros (`vehiculeDuHeros`) : s'il n'y en a pas, ou pas d'étoile, ou pas de garage sous la voiture, `return`. 2. Assez d'argent : payer, effacer les étoiles et le compteur, repeindre, réparer, message. 3. Sinon : le message du prix, si `dureeMessage` vaut 0.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Type de la case sous la voiture : typeDeCaseAuPixel(&carte, voiture->x, voiture->y) (bloc B). Nouvelle couleur : (couleur + hasardEntre(1, NB_COULEURS_VEHICULE - 1)) % NB_COULEURS_VEHICULE. Exemple analogue : pour tirer un autre jour que mercredi (3), on avance de 1 à 6 jours : (3 + hasardEntre(1, 6)) % 7 ne vaut jamais 3.

</details>


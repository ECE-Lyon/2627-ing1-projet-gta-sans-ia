# Indices — bloc E : Les missions (semaine 3)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Une mission au hasard

Fonctions : `genererMission` — fichier `logique/mission.c` — tests : `testMissionMalletteCoherente, testMissionVoitureCoherente, testLesDeuxTypesSortentAuHasard`

<details><summary>Indice 1 — une question pour démarrer</summary>

Écrivez sur papier, pour chaque type de mission, la liste des champs de `Mission` à remplir. Lesquels dépendent du hasard ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Tirer le type. 2. Mallette : départ, puis arrivée (loin du départ), récompense, chrono. 3. Voiture : modèle, receleur (arrivée = départ), récompense selon le modèle (`switch`), chrono. 4. État et compteur de résultat.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Mallette : trottoirAuHasardLoinDe(carte, joueurX, joueurY, 12 × TAILLE_CASE, 40 × TAILLE_CASE, &ligneDepart, &colonneDepart) ; calculer les centres du départ (centreDeCase) ; trottoirAuHasardLoinDe(..., 20 × TAILLE_CASE, 60 × TAILLE_CASE, ...) pour l'arrivée. Récompense = 100 + (int) (distance départ-arrivée / TAILLE_CASE) × 10. Chrono = (int) (trajet / 5) + 15 × IMAGES_PAR_SECONDE. Voiture : modeleDemande ← hasardEntre(MODELE_BERLINE, MODELE_CAMIONNETTE).

</details>


## Partie 2 — La machine à états

Fonctions : `mettreAJourMission` — fichier `logique/mission.c` — tests : `testDecrocherLaCabine, testMalletteDuDebutALaFin, testVoitureLivreeChezLeReceleur`

<details><summary>Indice 1 — une question pour démarrer</summary>

Dessinez le schéma des états (des bulles) avec des flèches entre elles. Sur chaque flèche, écrivez la condition qui la déclenche.

</details>

<details><summary>Indice 2 — la démarche</summary>

Un `switch` sur `pMission->etat`. Dans chaque `case`, une série de `if / else if` dans l'ordre : d'abord les conditions de réussite ou de changement d'état, en dernier le chrono. Calculez une fois au début : le véhicule du héros, sa position, et « le héros conduit le bon modèle ».

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Arrivée d'une mission voiture : reussirMission(partie, recompenseVoiture(recompense, véhicule->degats)) ; puis véhicule->actif ← 0 et joueur.indiceVehicule ← -1. Message avec le nom du modèle : snprintf(texte, NB_MAX_CARACTERES_MESSAGE, "« Il me faut une %s. »", nomModele(...)). REUSSIE / ECHOUEE : deux `case` qui se suivent peuvent partager le même code.

</details>


## Partie 3 — Chrono et récompenses

Fonctions : `avancerChrono`, `penaliserChoc`, `recompenseVoiture`, `secondesRestantes` — fichier `logique/mission.c` — tests : `testChronoEcoule, testPenaliteDesChocs, testRecompenseVoitureSelonDegats, testSecondesRestantesArrondiesAuDessus`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pour chaque fonction, calculez à la main les exemples de la spécification. Pour l'arrondi : 7 / 3 vaut 2 en C ; comment obtenir 3 ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Chrono : ne rien faire s'il est déjà à 0 ; sinon décrémenter et renvoyer la comparaison avec 0. Choc : sortir tout de suite si ce n'est pas une mallette en cours de livraison. Récompense : borner les dégâts, puis la formule (en multipliant AVANT de diviser).

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Arrondi au-dessus de a / b (entiers positifs) : (a + b - 1) / b. Exemple analogue : combien de bus de 50 places pour 120 élèves ? (120 + 49) / 50 = 3. Pénalité : recompense ← recompense - recompense / 10, puis si recompense < 10, recompense ← 10.

</details>


## Partie 4 — Les textes de la consigne

Fonctions : `texteConsigne` — fichier `logique/mission.c` — tests : `testConsigneMallette, testConsigneVoitureNommeLeModele, testConsigneSelonLEtat`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pourquoi `snprintf` reçoit-il la taille du tableau, alors que `printf` non ? Que se passerait-il avec `sprintf` si le texte était trop long ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Un `switch` sur l'état ; dans chaque cas, un `if` sur le type de mission, puis un `snprintf`. Les états « réussie » et « ratée » peuvent avoir leur propre `case`, et `default` sert de filet de sécurité.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue : afficher « Il reste 3 places dans le bus 12 » dans un tableau `message` de 40 caractères : snprintf(message, 40, "Il reste %d places dans le bus %d", places, numero). Pour un nom (une chaîne) : %s, avec la chaîne en paramètre, par exemple nomModele(pMission->modeleDemande).

</details>


## Partie 5 — La cabine et la flèche

Fonctions : `choisirCabine`, `objectifMission` — fichier `logique/mission.c` — tests : `testUneCabineSonneAuDepart, testCabineProcheDuHeros, testObjectifMallette, testObjectifVoitureLaPlusProche`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pour la cabine : pourquoi ne pas tirer n'importe quelle cabine de la ville ? Pourquoi limiter le nombre d'essais ? Pour l'objectif : quelle position la flèche doit-elle montrer à chaque étape de la mission ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Cabine : retenir l'ancienne cabine, puis une boucle d'au plus 60 essais qui tire une cabine et s'arrête (`break`) dès qu'elle convient ; enfin, ranger la cabine tirée dans la mission. Objectif : un `switch` sur l'état ; pour la mission voiture, une recherche du minimum (on garde la meilleure distance et on écrit la position à travers les pointeurs).

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Cabine convenable : trouverCaseAuHasard a renvoyé 1, ET (ligne, colonne) différente de l'ancienne, ET distance(centre de la case, héros) < 45 × TAILLE_CASE. Voiture : meilleure ← 1e9f, trouvé ← 0 ; pour chaque véhicule actif du modèle demandé : d ← distance au héros ; si d < meilleure : meilleure ← d, *pX ← x du véhicule, *pY ← y, trouvé ← 1. Renvoyer trouvé. Pour une case : *pX ← centreDeCase(colonne), *pY ← centreDeCase(ligne).

</details>


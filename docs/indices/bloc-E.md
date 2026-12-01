# Indices — bloc E : Les missions (étape 3)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Une mission au hasard

Fonctions : `genererMission` — fichier `logique/mission.c` — tests : `testMissionMalletteCoherente, testMissionVoitureCoherente, testMalletteDuDebutALaFin`

<details><summary>Indice 1 — une question pour démarrer</summary>

Écrivez sur papier, pour chaque type de mission, la liste des champs de `Mission` à remplir. Lesquels dépendent du hasard ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Tirer le type. 2. Mallette : départ, puis arrivée (loin du départ), récompense, chrono. 3. Voiture : modèle, receleur (arrivée = départ), récompense selon le modèle (`switch`), chrono. 4. État et compteur de résultat.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Mallette : trottoirAuHasardLoinDe(carte, joueurX, joueurY, 12 × TAILLE_CASE, &ligneDepart, &colonneDepart) ; calculer les centres du départ (centreDeCase) ; trottoirAuHasardLoinDe(..., 20 × TAILLE_CASE, ...) pour l'arrivée. Récompense = 100 + (int) (distance départ-arrivée / TAILLE_CASE) × 10. Chrono = (int) (trajet / 5) + 15 × IMAGES_PAR_SECONDE. Voiture : modeleDemande ← hasardEntre(MODELE_BERLINE, MODELE_CAMIONNETTE).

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


## Partie 4 — Consigne et objectif

Fonctions : `texteConsigne`, `objectifMission` — fichier `logique/mission.c` — tests : `testConsigneEtObjectif, testConsigneSelonLEtat, testObjectifVoitureLaPlusProche`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pourquoi `snprintf` reçoit-il la taille du tableau, alors que `printf` non ? Que se passerait-il avec `sprintf` si le texte était trop long ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`texteConsigne` : un `switch` sur l'état ; dans chaque cas, un `if` sur le type de mission, puis un `snprintf`. `objectifMission` : même `switch` ; pour la mission voiture, une recherche du minimum comme au bloc C (on garde la meilleure distance et on écrit la position à travers les pointeurs).

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Recherche de la voiture : meilleure ← un très grand nombre (1e9f), trouvé ← 0 ; pour chaque véhicule actif du modèle demandé : d ← distance au héros ; si d < meilleure : meilleure ← d, *pX ← x du véhicule, *pY ← y, trouvé ← 1. Renvoyer trouvé. Pour les cases : *pX ← centreDeCase(colonne), *pY ← centreDeCase(ligne).

</details>


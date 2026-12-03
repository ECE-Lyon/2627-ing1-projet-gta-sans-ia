# Indices — bloc C : En voiture ! (semaine 2)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Monter et descendre

Fonctions : `trouverVehiculeLePlusProche`, `prendreOuQuitterVehicule` — fichier `logique/vehicule.c, logique/partie.c` — tests : `testPlusProcheDansLaDistance, testAucunVehiculeDisponible, testMonterPuisDescendre, testTropLoinPourMonter`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pour trouver le plus proche : comment cherchez-vous la plus petite valeur d'un tableau de notes ? Que faut-il retenir pendant le parcours (la valeur ? sa position ?)

</details>

<details><summary>Indice 2 — la démarche</summary>

Le plus proche : `meilleur = -1`, puis pour chaque véhicule actif, calculer sa distance ; s'il est à `distanceMax` au plus et (aucun meilleur encore OU plus proche que le meilleur), il devient le meilleur. Monter/descendre : d'abord `vehiculeDuHeros` ; s'il n'est pas `NULL`, on essaie de descendre et on s'arrête ; sinon on cherche un véhicule, puis un `switch` sur son rôle.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Descendre : si |vitesse| < 1 et que `placerHerosACote` renvoie 1, mettre le rôle à `ROLE_GAREE`, la vitesse à 0 et `indiceVehicule` à -1 ; dans tous les cas, quitter la fonction (`return`). Monter : indice ← le plus proche (distance `DISTANCE_MAX_MONTEE`) ; si -1, quitter. Selon le rôle : trafic → conducteur en fuite + 1 étoile + message ; police → 2 étoiles + message. Enfin : rôle ← `ROLE_JOUEUR`, `attente` et `etourdi` ← 0, `indiceVehicule` ← indice, `enMouvement` ← 0.

</details>


## Partie 2 — Accélérer, freiner, reculer

Fonctions : `changerVitesseVehicule` — fichier `logique/vehicule.c` — tests : `testAccelerationLimitee, testFreinagePuisMarcheArriere, testFrottement, testPanne`

<details><summary>Indice 1 — une question pour démarrer</summary>

Écrivez sur papier la vitesse d'une berline image après image : à l'arrêt, puis 3 images d'accélération, puis 3 images sans rien toucher.

</details>

<details><summary>Indice 2 — la démarche</summary>

Une structure `if / else if / else` pour les trois situations (accélérer, freiner, rien), puis UN seul bornage pour tout le monde à la fin avec `bornerReel`.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Algorithme : si accelerer, vitesse += m.acceleration ; sinon si freiner, alors si vitesse > 0 : vitesse -= m.freinage, sinon : vitesse -= m.acceleration × 0,6 ; sinon : vitesse -= vitesse × FROTTEMENT, puis si |vitesse| < 0,02 (`fabsf`), vitesse ← 0. Pour finir : vitesse ← bornerReel(vitesse, -vitesseMax × 0,4, vitesseMax).

</details>


## Partie 3 — Le volant

Fonctions : `tournerVehicule` — fichier `logique/vehicule.c` — tests : `testNeTournePasALArret, testTourneEnRoulantEtAvanceSelonLAngle, testVolantInverseEnMarcheArriere`

<details><summary>Indice 1 — une question pour démarrer</summary>

Essayez dans une vraie voiture (ou imaginez) : en marche arrière, si vous tournez le volant à droite, de quel côté part l'arrière ? et l'avant ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Si la voiture roule : calculer le sens (+1 ou -1), le facteur (borné entre 0 et 1), puis ajouter (droite - gauche) × maniabilité × sens × facteur à l'angle, et le ramener entre -π et π.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Algorithme : si |vitesse| > 0,1 : sens ← (vitesse > 0 ? 1 : -1) ; facteur ← bornerReel(|vitesse| / 4, 0, 1) ; angle ← angle + (tournerDroite - tournerGauche) × m.maniabilite × sens × facteur ; angle ← differenceAngles(0, angle). L'opérateur ternaire `condition ? a : b` est pratique pour le sens.

</details>


## Partie 4 — Les modèles et le décor

Fonctions : `caracteristiquesModele`, `positionLibreVehicule` — fichier `logique/vehicule.c` — tests : `testModelesDifferents, testLeNezDansLeMur, testCollisionAvecUnBatiment`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pour les modèles : une variable `ModeleVehicule m;`, un `switch` sur le modèle, et un `return m;` à la fin. Pour le décor : dessinez une voiture vue de dessus et posez dessus deux carrés qui la couvrent. Où sont leurs centres ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Modèles : dans chaque `case`, remplir les 6 champs de `m` (`m.vitesseMax = ...;`), sans oublier `break` ; `default` pour la berline. Décor : demi-côté = largeur / 2 - 1 ; décalage = longueur / 2 - demi-côté ; (dx, dy) = (cos, sin) de l'angle × décalage ; libre si `zoneLibre` au point avant (x + dx, y + dy) ET au point arrière (x - dx, y - dy).

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Exemple analogue : une fonction `tarifs(int categorie)` qui renvoie une structure `Tarif` (prix, réduction) remplie dans un `switch`, avec `default` pour le plein tarif. Pour le décor : les caractéristiques du véhicule s'obtiennent avec `ModeleVehicule m = caracteristiquesModele(pVehicule->modele);`, puis on lit `m.largeur` et `m.longueur`.

</details>


## Partie 5 — Les chocs entre véhicules

Fonctions : `resoudreCollisionVehicules` — fichier `logique/vehicule.c` — tests : `testCollisionEntreDeuxVehicules, testPasDeChocEntreDeuxVoies, testPetitChocSansDegats`

<details><summary>Indice 1 — une question pour démarrer</summary>

Dessinez deux voitures qui se touchent par le coin, avec leurs deux cercles chacune. Quels cercles se chevauchent ? Dans quelle direction faut-il pousser chaque voiture pour les séparer ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Deux boucles imbriquées (sensA, sensB) qui gardent la plus petite distance entre centres et le vecteur unitaire de A vers B. 2. Sortir si pas de chevauchement. 3. Écarter chacun de la moitié du chevauchement (si la place est libre). 4. Calculer l'impact AVANT de diviser les vitesses. 5. Dégâts et valeur renvoyée.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Détail : meilleureD ← un très grand nombre (1e9f), ux ← 1, uy ← 0 (au cas où les centres seraient confondus) ; pour chaque paire, d ← distance des centres ; si d < meilleureD : meilleureD ← d et, si d > 0,01, ux ← (bx - ax) / d, uy ← (by - ay) / d. Chevauchement = rayonA + rayonB - meilleureD. A va en (x - ux × recul, y - uy × recul), B en (x + ux × recul, y + uy × recul). Exemple analogue : deux billes qui se recouvrent sont repoussées chacune de la moitié du recouvrement, le long de la ligne qui joint leurs centres.

</details>


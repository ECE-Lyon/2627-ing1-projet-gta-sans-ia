# Indices — bloc F : Recherché ! (semaine 3)

> **Règle du jeu :** cherchez d'abord seul, puis avec un coéquipier. Ouvrez les indices **un par un**, et notez dans votre fichier de réponses le niveau d'indice que vous avez utilisé (ce n'est pas pénalisé : c'est votre explication à l'oral qui compte).

## Partie 1 — Les étoiles

Fonctions : `ajouterEtoiles`, `faireBaisserEtoiles`, `herosVuParLaPolice` — fichier `logique/police.c` — tests : `testEtoilesBornees, testLesEtoilesBaissentQuandOnNEstPasVu, testEtreVuRemetLeCompteurAZero, testHerosVuParLaPolice`

<details><summary>Indice 1 — une question pour démarrer</summary>

Qu'est-ce qui doit se passer pour le joueur quand il s'éloigne de la police ? Et quand une voiture de police le revoit ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Ajouter : additionner, borner, remettre le compteur à 0. Baisser : si pas d'étoile ou vu → compteur à 0 et c'est tout ; sinon compteur + 1 et, s'il atteint la durée, une étoile de moins et compteur à 0. Vu : parcourir les véhicules et renvoyer 1 dès qu'une police convient.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Pour `herosVuParLaPolice`, les 4 conditions sur le véhicule i : actif, rôle ROLE_POLICE, etourdi vaut 0, et distance(véhicule, héros) < DISTANCE_VUE_POLICE. Si les 4 sont vraies : renvoyer 1. Après la boucle : renvoyer 0. Exemple analogue : chercher s'il y a au moins un élève de plus de 18 ans dans la classe.

</details>


## Partie 2 — La police arrive

Fonctions : `apparitionPolice` — fichier `logique/police.c` — tests : `testLaPoliceApparaitLoin, testPasDePoliceSansPlace, testLaPoliceDansLeSensDeLaVoie`

<details><summary>Indice 1 — une question pour démarrer</summary>

Relisez votre `apparitionVehiculeTrafic` (ou celle de votre coéquipier). Quelles lignes restent identiques, lesquelles changent ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Même démarche : case libre du tableau, boucle d'essais avec `continue` pour chaque raison de refuser, initialisation. Les différences : un intervalle de distance (ni trop près, ni trop loin), le modèle et le rôle de police, pas de couleur ni de direction de trafic.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Conditions de refus, à tester dans l'ordre : pas une voie (VOIE_AUCUNE ou VOIE_CARREFOUR) ; distance au héros < 16 × TAILLE_CASE OU > 30 × TAILLE_CASE ; un véhicule déjà présent à moins de 2,5 × TAILLE_CASE (trouverVehiculeLePlusProche ≥ 0).

</details>


## Partie 3 — La poursuite

Fonctions : `valeurDistance`, `descendreDistances` — fichier `logique/police.c` — tests : `testValeurDistance, testDescendreLesDistances, testDescendreSansPasserParLesMurs, testLaPoliceSeRapproche`

<details><summary>Indice 1 — une question pour démarrer</summary>

Imaginez une montagne dont l'altitude de chaque case est sa distance au héros (le héros est en bas, à 0). Pour le rejoindre, de quel côté faut-il marcher à chaque pas ? Que représente une case à -1 ?

</details>

<details><summary>Indice 2 — la démarche</summary>

`valeurDistance` : si la case n'est pas sur la carte, -1 ; sinon lire le bon tableau. `descendreDistances` : répéter nbPas fois : partir de la case actuelle comme « meilleure », regarder les 4 voisines, garder celle dont la valeur est positive ou nulle ET plus petite que la meilleure, puis s'y déplacer.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Voisines avec deux tableaux : deltaL = {0, 1, 0, -1} et deltaC = {1, 0, -1, 0} ; la voisine numéro d est (ligne + deltaL[d], colonne + deltaC[d]). Exemple analogue : un randonneur dans le brouillard qui, à chaque pas, regarde les 4 directions et descend vers la plus basse, sans jamais marcher dans un lac (les cases à -1).

</details>


## Partie 4 — L'arrestation

Fonctions : `verifierArrestation`, `appliquerArrestation` — fichier `logique/police.c` — tests : `testArrestationAPied, testPasDArrestationSiLaPoliceEstAveuglee, testSanctionDeLArrestation, testFinDePartieSansChance`

<details><summary>Indice 1 — une question pour démarrer</summary>

Pourquoi un compteur plutôt qu'une arrestation immédiate dès que la police touche le héros ? Qu'est-ce que cela change pour le joueur ?

</details>

<details><summary>Indice 2 — la démarche</summary>

Vérifier : parcourir les polices pour savoir si le héros est coincé (une variable 0/1), puis mettre à jour le compteur, puis tester s'il atteint la durée. Appliquer : une liste d'actions dans l'ordre de la spécification, puis un `if` sur les chances restantes.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Mission ratée : si l'état est ALLER_DEPART ou ALLER_ARRIVEE, état ← MISSION_ECHOUEE et compteurResultat ← DUREE_RESULTAT_MISSION. Retirer 2 au compteur sans passer sous 0 : borner(compteur - 2, 0, DUREE_ARRESTATION). Calculez l'amende AVANT de retirer l'argent (sinon vous affichez la mauvaise valeur).

</details>


## Partie 5 — Le tableau des records

Fonctions : `insererScore` — fichier `logique/scores.c` — tests : `testPremierScore, testRangementDecroissant, testTableauPleinScoreTropFaible, testTableauPleinLeDernierTombe, testScoreEgalPlaceApres`

<details><summary>Indice 1 — une question pour démarrer</summary>

Rangez à la main 5 cartes numérotées dans l'ordre décroissant, puis insérez-en une sixième. Que faites-vous avec les cartes qui suivent ?

</details>

<details><summary>Indice 2 — la démarche</summary>

1. Chercher la position : le premier indice dont le score est strictement plus petit (sinon : la fin). 2. Si cette position est hors du tableau : -1. 3. Décaler vers la fin, en partant de la fin. 4. Écrire le score, augmenter nbScores s'il reste de la place, renvoyer la position.

</details>

<details><summary>Indice 3 — l'algorithme en français</summary>

Décalage : dernier ← nbScores si le tableau n'est pas plein, sinon NB_MEILLEURS_SCORES - 1 (le dernier tombe) ; pour i allant de dernier jusqu'à position + 1 en descendant : scores[i] ← scores[i - 1]. Si on partait du début, chaque case écraserait la suivante avant qu'on l'ait recopiée.

</details>


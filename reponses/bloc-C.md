# Questions de compréhension — bloc C : En voiture ! (étape 2)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

| Partie | Membre (prénom et login) | Niveau d'indice utilisé (0 à 3) |
|---|---|---|
| 1 — Monter et descendre | | |
| 2 — Accélérer, freiner, reculer | | |
| 3 — Le volant | | |
| 4 — La carrosserie dans le décor | | |

## Partie 1 — Monter et descendre

**1. Votre partie.** Dans `trouverVehiculeLePlusProche`, pourquoi faut-il ignorer les véhicules dont `actif` vaut 0 ? Que se passerait-il sinon ?

Réponse :


**2. Décoder le code fourni.** Dans `vehiculeDuHeros` (`logique/partie.c`), que renvoie la fonction quand le héros est à pied ? Pourquoi renvoyer un pointeur plutôt qu'une copie du véhicule ?

Réponse :


**3. Une notion.** Pourquoi le jeu utilise-t-il un tableau de taille fixe avec un champ `actif` plutôt qu'une allocation dynamique ? Que se passe-t-il quand le tableau est plein ?

Réponse :


## Partie 2 — Accélérer, freiner, reculer

**1. Votre partie.** Pourquoi met-on la vitesse à 0 quand elle devient très petite ? Que se passerait-il sinon avec le frottement ?

Réponse :


**2. Décoder le code fourni.** Dans `piloterVehicule` (`logique/vehicule.c`), pourquoi `vitesseMax` est-elle multipliée par 0.6 dans l'herbe ? Comment cette valeur arrive-t-elle jusqu'à votre fonction ?

Réponse :


**3. Une notion.** Pourquoi écrit-on `0.6f` et pas `0.6` ? Que fait `fabsf`, et pourquoi pas `abs` ?

Réponse :


## Partie 3 — Le volant

**1. Votre partie.** Pourquoi une voiture arrêtée ne peut-elle pas tourner, alors que le piéton le peut ?

Réponse :


**2. Décoder le code fourni.** Dans `piloterVehicule` (`logique/vehicule.c`), expliquez les lignes `nouveauX = ...` et `nouveauY = ...`. Pourquoi ne pas modifier directement `pVehicule->x` ?

Réponse :


**3. Une notion.** Un angle de 2π est-il différent d'un angle de 0 ? Pourquoi garde-t-on l'angle entre -π et π ?

Réponse :


## Partie 4 — La carrosserie dans le décor

**1. Votre partie.** Pourquoi deux carrés le long de la voiture plutôt qu'un seul grand carré centré ? Dessinez un cas où un seul carré se tromperait.

Réponse :


**2. Décoder le code fourni.** Dans `resoudreCollisionVehicules` (`logique/vehicule.c`), à quoi servent les deux cercles par véhicule ? Que fait-on quand deux cercles se chevauchent ?

Réponse :


**3. Une notion.** Que représente `(x - ax) * sx + (y - ay) * sy` (produit scalaire) ? Que signifie un résultat négatif ?

Réponse :


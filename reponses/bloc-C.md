# Questions de compréhension — bloc C : En voiture ! (semaine 2)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Monter et descendre | règles | | | |
| 2 — Accélérer, freiner, reculer | déplacements | | | |
| 3 — Le volant | déplacements | | | |
| 4 — Les modèles et le décor | collisions | | | |
| 5 — Les chocs entre véhicules | collisions | | | |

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


## Partie 4 — Les modèles et le décor

**1. Votre partie.** Pourquoi deux carrés le long de la voiture plutôt qu'un seul grand carré centré ? Dessinez un cas où un seul carré se tromperait.

Réponse :


**2. Décoder le code fourni.** Dans `distanceAuVehicule` (`logique/vehicule.c`), à quoi sert `bornerReel(t, 0, 1)` ? Que représente le point (arriereX + t × segX, arriereY + t × segY) ?

Réponse :


**3. Une notion.** Que se passe-t-il en mémoire quand une fonction renvoie une structure (`return m;`) ? Le programme appelant reçoit-il `m` lui-même ou une copie ?

Réponse :


## Partie 5 — Les chocs entre véhicules

**1. Votre partie.** Pourquoi deux cercles par véhicule plutôt qu'un seul ? Que se passerait-il, avec un seul grand cercle, pour deux voitures côte à côte sur deux voies voisines ?

Réponse :


**2. Décoder le code fourni.** Dans `gererCollisionsVehicules` (`logique/partie.c`), combien de paires de véhicules teste-t-on à chaque image ? Pourquoi la boucle intérieure commence-t-elle à `i + 1` ?

Réponse :


**3. Une notion.** Pourquoi calcule-t-on l'impact avant de diviser les vitesses par 2 ? Qu'est-ce qu'un vecteur unitaire, et pourquoi en a-t-on besoin pour écarter les voitures ?

Réponse :


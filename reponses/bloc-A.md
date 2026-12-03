# Questions de compréhension — bloc A : La boîte à outils (semaine 1)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Bornes et intervalles | règles | | | |
| 2 — Pixels et cases | déplacements | | | |
| 3 — Distances et rectangles | collisions | | | |
| 4 — Le hasard | hasard | | | |
| 5 — Les angles | déplacements | | | |

## Partie 1 — Bornes et intervalles

**1. Votre partie.** Que renvoie votre `borner(5, 10, 0)` (min plus grand que max) ? Est-ce que cela peut arriver dans le jeu ?

Réponse :


**2. Décoder le code fourni.** Dans `piloterVehicule` (`logique/vehicule.c`), les dégâts sont bornés avec `borner(...)`. Que se passerait-il sans ce bornage après de nombreux chocs (pensez à l'affichage de la fumée et à la panne) ?

Réponse :


**3. Une notion.** Pourquoi deux fonctions `borner` et `bornerReel` plutôt qu'une seule ? Que se passe-t-il si on appelle `borner(2.7f, 0, 10)` ?

Réponse :


## Partie 2 — Pixels et cases

**1. Votre partie.** Pourquoi `pixelVersCase(-1)` doit-il valoir -1 et pas 0 ? Dans quelle situation le jeu demande-t-il la case d'un pixel négatif ?

Réponse :


**2. Décoder le code fourni.** Dans `typeDeCaseAuPixel` (`logique/carte.c`), expliquez chaque ligne : pourquoi convertit-on d'abord les pixels en cases ?

Réponse :


**3. Une notion.** Quelle est la différence entre `7 / 2`, `7 / 2.0f` et `(int) 3.9f` en C ? Où cela compte-t-il dans votre partie ?

Réponse :


## Partie 3 — Distances et rectangles

**1. Votre partie.** Deux rectangles qui se touchent par un bord se chevauchent-ils pour votre fonction ? Montrez-le avec un exemple chiffré.

Réponse :


**2. Décoder le code fourni.** Dans `trottoirAuHasardLoinDe` (`logique/mission.c`), à quoi sert la boucle de 100 essais ? Que se passe-t-il si aucun trottoir n'est assez loin ?

Réponse :


**3. Une notion.** Pourquoi `sqrtf` et pas `sqrt` ? Que faut-il inclure pour l'utiliser ? Comment pourrait-on comparer deux distances sans calculer de racine carrée ?

Réponse :


## Partie 4 — Le hasard

**1. Votre partie.** Pourquoi `hasardEntre(a, b)` contient-il un « + 1 » ? Que donnerait votre fonction sans lui pour `hasardEntre(1, 6)` ?

Réponse :


**2. Décoder le code fourni.** Dans `trouverCaseAuHasard` (`logique/carte.c`), pourquoi compte-t-on d'abord les cases avant de tirer un numéro, au lieu de tirer des cases au hasard jusqu'à tomber sur la bonne ?

Réponse :


**3. Une notion.** Pourquoi les tests appellent-ils `srand(42)` et le jeu `srand(time(NULL))` ? Que se passerait-il si le jeu appelait `srand(time(NULL))` à chaque image ?

Réponse :


## Partie 5 — Les angles

**1. Votre partie.** Que renvoie votre `differenceAngles(0, 7)` ? Vérifiez à la main que la direction obtenue est bien la même que 7 radians.

Réponse :


**2. Décoder le code fourni.** Dans `tournerJoueur` (`logique/joueur.c`), pourquoi appelle-t-on `differenceAngles(0, pJoueur->angle)` après avoir tourné ? Que deviendrait l'angle après 10 minutes à tourner en rond sans cette ligne ?

Réponse :


**3. Une notion.** Pourquoi `atan2f(dy, dx)` et pas `atanf(dy / dx)` ? Que donnerait `atanf` pour un point situé à gauche (dx négatif), et pour dx = 0 ?

Réponse :


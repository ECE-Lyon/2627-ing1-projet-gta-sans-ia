# Questions de compréhension — bloc G : Le pistolet à peinture (semaine 4)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Tirer | déplacements | | | |
| 2 — La boule vole | déplacements | | | |
| 3 — Splash ! | collisions | | | |
| 4 — Repeindre | règles | | | |
| 5 — Le garage de peinture | règles | | | |

## Partie 1 — Tirer

**1. Votre partie.** Pourquoi la boule part-elle de l'avant de la voiture et pas de son centre ? Que se passerait-il au premier déplacement ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPartie` (`logique/partie.c`), à quoi sert `compteurTir` ? Que se passe-t-il si on maintient F appuyée ?

Réponse :


**3. Une notion.** Pourquoi un `return` dans la boucle plutôt qu'un `break` ? Y a-t-il une différence ici ?

Réponse :


## Partie 2 — La boule vole

**1. Votre partie.** Une boule très rapide (60 pixels par image) pourrait-elle traverser un mur fin sans le toucher ? Pourquoi ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourProjectiles` (`logique/peinture.c`), pourquoi teste-t-on `actif` après `deplacerProjectile` avant d'appeler `toucherCible` ?

Réponse :


**3. Une notion.** Qu'est-ce qu'une structure passée par pointeur ? Que se passerait-il si `deplacerProjectile` recevait un `Projectile` (sans `*`) ?

Réponse :


## Partie 3 — Splash !

**1. Votre partie.** Pourquoi la voiture du héros est-elle ignorée ? Que se passerait-il au moment du tir sinon ?

Réponse :


**2. Décoder le code fourni.** Dans `dessinerPieton` (`moteur/affichage.c`), comment voit-on qu'un passant est étourdi ? Pourquoi est-ce important pour le cadre du projet ?

Réponse :


**3. Une notion.** Dans `for (j = 0; j < NB_MAX_PIETONS && pBoule->actif; j++)`, quand la condition est-elle évaluée ? Combien de tours fait la boucle si la boule est déjà inactive ?

Réponse :


## Partie 4 — Repeindre

**1. Votre partie.** Que se passe-t-il si on inverse l'ordre « ajouter l'étoile » et « mettre etourdi à DUREE_ETOURDI » dans le cas de la police ?

Réponse :


**2. Décoder le code fourni.** Dans `piloterPolice` (`logique/police.c`), que fait une voiture de police aveuglée ? Pendant combien de temps ?

Réponse :


**3. Une notion.** Pourquoi `(couleur + 1) % NB_COULEURS_VEHICULE` ne dépasse-t-il jamais le nombre de couleurs ? Que vaut-il pour la dernière couleur ?

Réponse :


## Partie 5 — Le garage de peinture

**1. Votre partie.** Pourquoi le garage ne fait-il rien quand le héros n'a pas d'étoile ? Que perdrait le joueur sinon ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPolice` (`logique/police.c`), à quel moment `verifierGaragePeinture` est-elle appelée ? Que se passe-t-il pour les voitures de police quand les étoiles tombent à 0 ?

Réponse :


**3. Une notion.** Que renvoie `vehiculeDuHeros` quand le héros est à pied ? Que se passerait-il si on écrivait `pHeros->x` sans tester ce cas ?

Réponse :


# Questions de compréhension — bloc E : Les missions (semaine 3)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Une mission au hasard | hasard | | | |
| 2 — La machine à états | règles | | | |
| 3 — Chrono et récompenses | règles | | | |
| 4 — Les textes de la consigne | affichage | | | |
| 5 — La cabine et la flèche | hasard | | | |

## Partie 1 — Une mission au hasard

**1. Votre partie.** Pourquoi le chrono d'une mallette dépend-il de la position du héros, alors que celui d'une voiture est fixe ?

Réponse :


**2. Décoder le code fourni.** Dans `trottoirAuHasardLoinDe` (`logique/mission.c`), pourquoi tire-t-on des cases dans un carré autour du point, plutôt que n'importe où sur la carte ? À quoi sert la deuxième boucle ?

Réponse :


**3. Une notion.** Qu'est-ce qu'un `enum` ? Quel est l'avantage de `MISSION_MALLETTE` par rapport à un simple 0 ?

Réponse :


## Partie 2 — La machine à états

**1. Votre partie.** Que se passe-t-il dans votre code si le héros descend de la voiture demandée juste avant d'arriver chez le receleur ?

Réponse :


**2. Décoder le code fourni.** Dans `reussirMission` (`logique/mission.c`), comment fonctionne le multiplicateur ? Pourquoi est-il borné ?

Réponse :


**3. Une notion.** Qu'est-ce qu'une machine à états ? Citez une autre machine à états dans le jeu (indice : regardez `Partie.etat`).

Réponse :


## Partie 3 — Chrono et récompenses

**1. Votre partie.** Pourquoi `avancerChrono` renvoie-t-il 1 une seule fois, et pas à chaque image où le chrono vaut 0 ?

Réponse :


**2. Décoder le code fourni.** Dans `dessinerHud` (`moteur/affichage.c`), comment le chrono est-il affiché en minutes et secondes ? Que signifie `%02d` ?

Réponse :


**3. Une notion.** Pourquoi `recompense * (DEGATS_MAX - degats) / DEGATS_MAX` et pas `recompense * ((DEGATS_MAX - degats) / DEGATS_MAX)` ? Calculez les deux pour 400 $ et la moitié des dégâts.

Réponse :


## Partie 4 — Les textes de la consigne

**1. Votre partie.** Que se passe-t-il si `tailleTexte` est plus petit que la consigne ? Comment le test `testConsigneSelonLEtat` le vérifie-t-il ?

Réponse :


**2. Décoder le code fourni.** Dans `dessinerHud` (`moteur/affichage.c`), où la consigne est-elle dessinée ? Quelle taille de tableau le moteur vous donne-t-il, et pourquoi le chrono est-il affiché à part ?

Réponse :


**3. Une notion.** Qu'est-ce que le caractère `'\0'` à la fin d'une chaîne ? Que se passerait-il à l'affichage s'il manquait ?

Réponse :


## Partie 5 — La cabine et la flèche

**1. Votre partie.** Que fait votre `choisirCabine` si toutes les cabines de la ville sont à plus de 45 cases du héros ? Le jeu reste-t-il jouable ?

Réponse :


**2. Décoder le code fourni.** Dans `dessinerFleche` (`moteur/affichage.c`), comment la flèche jaune est-elle orientée vers votre objectif ? Pourquoi disparaît-elle près de l'objectif ?

Réponse :


**3. Une notion.** Pourquoi `objectifMission` « renvoie » la position par des pointeurs ? Pourrait-on renvoyer une structure à la place ?

Réponse :


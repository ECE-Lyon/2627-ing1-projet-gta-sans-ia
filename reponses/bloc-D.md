# Questions de compréhension — bloc D : Une ville vivante (semaine 2)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Le trafic apparaît | hasard | | | |
| 2 — Voies et carrefours | règles | | | |
| 3 — Les feux tricolores | règles | | | |
| 4 — Les passants | déplacements | | | |
| 5 — Garder ses distances | collisions | | | |

## Partie 1 — Le trafic apparaît

**1. Votre partie.** Pourquoi limite-t-on la recherche à 50 essais ? Que risquerait-on avec une boucle « tant qu'on n'a pas trouvé » ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourTrafic` (`logique/trafic.c`), quand et avec quelle distance minimale `apparitionVehiculeTrafic` est-elle appelée ? Pourquoi cette distance ?

Réponse :


**3. Une notion.** Que fait l'instruction `continue` dans une boucle ? Réécrivez mentalement votre boucle sans `continue` : qu'est-ce qui devient moins lisible ?

Réponse :


## Partie 2 — Voies et carrefours

**1. Votre partie.** Pourquoi teste-t-on la case située 2 rangées plus loin dans `voieDeLaCase` ? Que se passerait-il sans ce test au bord d'un carrefour ?

Réponse :


**2. Décoder le code fourni.** Dans `sortieCorrecte` (`logique/trafic.c`), que vérifie-t-on en avançant case par case ? Pourquoi un virage à gauche n'est-il possible que depuis certaines cases ?

Réponse :


**3. Une notion.** Pourquoi `(direction + 3) % 4` plutôt que `(direction - 1) % 4` pour tourner à gauche ? Que vaut `-1 % 4` en C ?

Réponse :


## Partie 3 — Les feux tricolores

**1. Votre partie.** Avec vos feux, y a-t-il un moment où les deux axes sont verts en même temps ? Vérifiez seconde par seconde.

Réponse :


**2. Décoder le code fourni.** Dans `deplacerVehiculeTrafic` (`logique/trafic.c`), que fait la voiture quand `doitSArreterAuFeu` renvoie 1 ? Et quand le feu repasse au vert ?

Réponse :


**3. Une notion.** Pourquoi une voiture déjà dans le carrefour ne doit-elle pas s'arrêter au feu rouge ? Qu'est-ce qu'un « interblocage » ?

Réponse :


## Partie 4 — Les passants

**1. Votre partie.** Pourquoi un passant qui est sur l'herbe a-t-il le droit d'aller sur le trottoir, alors qu'un passant sur le trottoir ne peut pas aller sur la route ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPietons` (`logique/pieton.c`), comment décide-t-on qu'un passant se met à fuir ? Que vaut alors son `angleFuite` ?

Réponse :


**3. Une notion.** Pourquoi `deltaColonne(direction)` est-il converti en `float` avant d'être multiplié ? Qu'est-ce qu'une conversion implicite ?

Réponse :


## Partie 5 — Garder ses distances

**1. Votre partie.** Pourquoi le héros n'est-il un obstacle que lorsqu'il est à pied ? Que se passerait-il, en voiture, si le trafic s'arrêtait devant lui ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourTrafic` (`logique/trafic.c`), que se passe-t-il quand `tropLoinDuHeros` renvoie 1 ? Pourquoi une nouvelle voiture apparaît-elle ensuite, et à quelle distance du héros ?

Réponse :


**3. Une notion.** Que calcule `dx * cos(angle) + dy * sin(angle)` (un produit scalaire) ? Pourquoi ce nombre est-il négatif pour un objet situé derrière la voiture ?

Réponse :


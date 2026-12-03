# Questions de compréhension — bloc B : Le héros à pied (semaine 1)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Avancer et reculer | déplacements | | | |
| 2 — Les cases où l'on peut marcher | règles | | | |
| 3 — Ne pas traverser les murs | collisions | | | |
| 4 — La caméra qui tourne | déplacements | | | |
| 5 — Tourner et s'animer | affichage | | | |

## Partie 1 — Avancer et reculer

**1. Votre partie.** Pourquoi le héros recule-t-il deux fois moins vite qu'il n'avance ? Où le changeriez-vous pour qu'il recule aussi vite ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPartie` (`logique/partie.c`), trouvez l'appel à `deplacerJoueurAPied` : dans quel cas n'est-il pas appelé, et pourquoi ?

Réponse :


**3. Une notion.** Que signifie `const Entrees *pEntrees` ? Que se passe-t-il si on écrit `pEntrees->haut = 0;` dans votre fonction ?

Réponse :


## Partie 2 — Les cases où l'on peut marcher

**1. Votre partie.** Pourquoi l'ordre des paramètres de `typeDeCase` (ligne, puis colonne) est-il l'inverse de celui des pixels (x, puis y) ? Que se passerait-il si on les inversait ?

Réponse :


**2. Décoder le code fourni.** Dans `piloterVehicule` (`logique/vehicule.c`), à quoi sert `typeDeCaseAuPixel` ? Quel effet a l'herbe sur la voiture ?

Réponse :


**3. Une notion.** Qu'est-ce qu'un `switch` dont plusieurs `case` n'ont pas de `break` ? Pourquoi est-ce pratique ici, et dangereux ailleurs ?

Réponse :


## Partie 3 — Ne pas traverser les murs

**1. Votre partie.** Si on donnait au héros la taille de deux cases, votre `zoneLibre` serait-elle encore juste ? Donnez un exemple où elle se tromperait.

Réponse :


**2. Décoder le code fourni.** Dans `placerHerosACote` (`logique/partie.c`), dans quel ordre essaie-t-on les positions de sortie du véhicule ? Que se passe-t-il si aucune n'est libre ?

Réponse :


**3. Une notion.** Dans l'expression `a && b && c && d`, si `a` vaut 0, les autres sont-ils calculés ? Qu'est-ce que cela change pour votre `zoneLibre` ?

Réponse :


## Partie 4 — La caméra qui tourne

**1. Votre partie.** Pourquoi la caméra ne copie-t-elle pas directement l'angle du héros ? Qu'est-ce que le joueur verrait ?

Réponse :


**2. Décoder le code fourni.** Dans `transformationCamera` (`moteur/affichage.c`), pourquoi tourne-t-on de `-cameraAngle - PI/2` ? Que verrait-on avec `+cameraAngle` ?

Réponse :


**3. Une notion.** Que signifie `float *pCameraX` ? Pourquoi cette fonction reçoit-elle des pointeurs au lieu de renvoyer une valeur ?

Réponse :


## Partie 5 — Tourner et s'animer

**1. Votre partie.** Que se passe-t-il si on appuie sur gauche et droite en même temps ? Est-ce le comportement voulu ?

Réponse :


**2. Décoder le code fourni.** Dans `dessinerHerosAPied` (`moteur/affichage.c`), quel champ du `Joueur` choisit l'image dessinée ? Pourquoi `% NB_IMAGES_MARCHE` ?

Réponse :


**3. Une notion.** Que vaut `7 % 4` ? Et `-1 % 4` en C ? Pourquoi le modulo est-il pratique pour une animation qui boucle ?

Réponse :


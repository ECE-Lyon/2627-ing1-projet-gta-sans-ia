# Questions de compréhension — bloc B : Le héros à pied (étape 1)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

| Partie | Membre (prénom et login) | Niveau d'indice utilisé (0 à 3) |
|---|---|---|
| 1 — Avancer et reculer | | |
| 2 — Ne pas traverser les murs | | |
| 3 — La caméra qui tourne | | |
| 4 — Tourner et s'animer | | |

## Partie 1 — Avancer et reculer

**1. Votre partie.** Pourquoi teste-t-on l'axe x puis l'axe y séparément ? Que se passe-t-il contre un mur si on teste les deux d'un coup ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPartie` (`logique/partie.c`), trouvez l'appel à `deplacerJoueurAPied` : dans quel cas n'est-il pas appelé, et pourquoi ?

Réponse :


**3. Une notion.** Que signifie `const Entrees *pEntrees` ? Que se passe-t-il si on écrit `pEntrees->haut = 0;` dans votre fonction ?

Réponse :


## Partie 2 — Ne pas traverser les murs

**1. Votre partie.** Si on donnait au héros la taille de deux cases, votre `zoneLibre` serait-elle encore juste ? Donnez un exemple où elle se tromperait.

Réponse :


**2. Décoder le code fourni.** Dans `placerHerosACote` (`logique/partie.c`), dans quel ordre essaie-t-on les positions de sortie du véhicule ? Que se passe-t-il si aucune n'est libre ?

Réponse :


**3. Une notion.** Qu'est-ce qu'un `switch` dont plusieurs `case` n'ont pas de `break` ? Pourquoi est-ce pratique ici, et dangereux ailleurs ?

Réponse :


## Partie 3 — La caméra qui tourne

**1. Votre partie.** Pourquoi la caméra ne copie-t-elle pas directement l'angle du héros ? Qu'est-ce que le joueur verrait ?

Réponse :


**2. Décoder le code fourni.** Dans `transformationCamera` (`moteur/affichage.c`), pourquoi tourne-t-on de `-cameraAngle - PI/2` ? Que verrait-on avec `+cameraAngle` ?

Réponse :


**3. Une notion.** Que signifie `float *pCameraX` ? Pourquoi cette fonction reçoit-elle des pointeurs au lieu de renvoyer une valeur ?

Réponse :


## Partie 4 — Tourner et s'animer

**1. Votre partie.** Que se passe-t-il si on appuie sur gauche et droite en même temps ? Est-ce le comportement voulu ?

Réponse :


**2. Décoder le code fourni.** Dans `dessinerHerosAPied` (`moteur/affichage.c`), quel champ du `Joueur` choisit l'image dessinée ? Pourquoi `% NB_IMAGES_MARCHE` ?

Réponse :


**3. Une notion.** Que vaut `7 % 4` ? Et `-1 % 4` en C ? Pourquoi le modulo est-il pratique pour une animation qui boucle ?

Réponse :


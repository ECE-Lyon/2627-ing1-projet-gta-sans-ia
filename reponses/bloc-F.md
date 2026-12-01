# Questions de compréhension — bloc F : Recherché ! (étape 3)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

| Partie | Membre (prénom et login) | Niveau d'indice utilisé (0 à 3) |
|---|---|---|
| 1 — Les étoiles | | |
| 2 — La police arrive | | |
| 3 — L'arrestation | | |
| 4 — Le tableau des records | | |

## Partie 1 — Les étoiles

**1. Votre partie.** Pourquoi le compteur de baisse repart-il à 0 quand on gagne une étoile ? Que se passerait-il sinon ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPolice` (`logique/police.c`), combien de voitures de police poursuivent le héros selon son nombre d'étoiles ?

Réponse :


**3. Une notion.** Pourquoi peut-on faire `return 1;` au milieu d'une boucle ? Que deviennent les tours de boucle restants ?

Réponse :


## Partie 2 — La police arrive

**1. Votre partie.** Pourquoi la police n'apparaît-elle jamais à moins de 16 cases ? Combien de cases voit-on à l'écran ?

Réponse :


**2. Décoder le code fourni.** Dans `piloterPolice` (`logique/police.c`), que fait la voiture quand elle est coincée contre un mur (`compteurManoeuvre`) ? Pourquoi braque-t-elle du côté opposé ?

Réponse :


**3. Une notion.** Votre fonction ressemble beaucoup à `apparitionVehiculeTrafic`. Comment pourrait-on éviter de répéter ce code ? Quels paramètres faudrait-il ?

Réponse :


## Partie 3 — L'arrestation

**1. Votre partie.** Que se passe-t-il avec votre code si le héros, en voiture, roule à pleine vitesse au milieu de trois voitures de police ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPartie` (`logique/partie.c`), que se passe-t-il pendant l'état `PARTIE_ARRESTATION` ? Qui appelle `appliquerArrestation`, et quand ?

Réponse :


**3. Une notion.** Pourquoi `pPartie->vehicules[i].actif = 0` suffit-il à « supprimer » une voiture ? Que devient sa case du tableau ?

Réponse :


## Partie 4 — Le tableau des records

**1. Votre partie.** Pourquoi le décalage doit-il partir de la fin ? Montrez ce qui se passe sur {80, 50} + 60 si on part du début.

Réponse :


**2. Décoder le code fourni.** Dans `terminerPartie` (`moteur/boucleDePartie.c`), que fait le moteur du rang renvoyé par votre fonction ?

Réponse :


**3. Une notion.** Pourquoi `TableauScores` contient-il `nbScores` en plus du tableau ? Que contiennent les cases au-delà de `nbScores` ?

Réponse :


# Questions de compréhension — bloc F : Recherché ! (semaine 3)

> Chaque membre répond **seul**, **avec ses mots**, aux 3 questions de **sa** partie, puis commite ce fichier **depuis son propre compte**. Une réponse recopiée ou générée ne vous aidera pas à l'oral : on vous posera ces questions, et d'autres.

Le tableau garde la trace de qui a fait quoi : au bloc suivant, personne ne reprend le même type de partie, et ce n'est pas toujours la même personne qui fait deux parties.

| Partie | Type | Membre (prénom et @login) | Deux parties dans ce bloc ? | Niveau d'indice utilisé (0 à 3) |
|---|---|---|---|---|
| 1 — Les étoiles | règles | | | |
| 2 — La police arrive | hasard | | | |
| 3 — La poursuite | déplacements | | | |
| 4 — L'arrestation | règles | | | |
| 5 — Le tableau des records | affichage | | | |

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


**2. Décoder le code fourni.** Dans `mettreAJourPolice` (`logique/police.c`), quand `apparitionPolice` est-elle appelée ? Que deviennent les voitures de police trop loin du héros ?

Réponse :


**3. Une notion.** Votre fonction ressemble beaucoup à `apparitionVehiculeTrafic`. Comment pourrait-on éviter de répéter ce code ? Quels paramètres faudrait-il ?

Réponse :


## Partie 3 — La poursuite

**1. Votre partie.** Pourquoi faut-il ignorer les voisines à -1 ? Que ferait la police sans ce test ?

Réponse :


**2. Décoder le code fourni.** Dans `calculerDistancesVersHeros` (`logique/police.c`), comment la carte des distances est-elle remplie ? Pourquoi la case du héros vaut-elle 0 ?

Réponse :


**3. Une notion.** Que signifie `int *pLigne` dans `descendreDistances` ? Pourquoi la fonction ne peut-elle pas simplement renvoyer la case d'arrivée avec `return` ?

Réponse :


## Partie 4 — L'arrestation

**1. Votre partie.** Que se passe-t-il avec votre code si le héros, en voiture, roule à pleine vitesse au milieu de trois voitures de police ?

Réponse :


**2. Décoder le code fourni.** Dans `mettreAJourPartie` (`logique/partie.c`), que se passe-t-il pendant l'état `PARTIE_ARRESTATION` ? Qui appelle `appliquerArrestation`, et quand ?

Réponse :


**3. Une notion.** Pourquoi `pPartie->vehicules[i].actif = 0` suffit-il à « supprimer » une voiture ? Que devient sa case du tableau ?

Réponse :


## Partie 5 — Le tableau des records

**1. Votre partie.** Pourquoi le décalage doit-il partir de la fin ? Montrez ce qui se passe sur {80, 50} + 60 si on part du début.

Réponse :


**2. Décoder le code fourni.** Dans `terminerPartie` (`moteur/boucleDePartie.c`), que fait le moteur du rang renvoyé par votre fonction ?

Réponse :


**3. Une notion.** Pourquoi `TableauScores` contient-il `nbScores` en plus du tableau ? Que contiennent les cases au-delà de `nbScores` ?

Réponse :


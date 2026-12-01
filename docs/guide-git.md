# 📘 Guide Git & GitHub du projet

> Vous savez déjà travailler seul sur une branche dans CLion (commit et push). Ce guide vous apprend à **travailler à plusieurs**.
> Raccourcis CLion indiqués pour Windows/Linux. Sur macOS, remplacez `Ctrl` par `⌘`.

## Sommaire

1. [Le vocabulaire en 2 minutes](#1-le-vocabulaire-en-2-minutes)
2. [Les règles d'or](#2-les-règles-dor)
3. [Récupérer une branche distante dans CLion](#3-récupérer-une-branche-distante-dans-clion)
4. [Commit et push : bien faire](#4-commit-et-push--bien-faire)
5. [Pull Requests : ouvrir, relire, approuver](#5-pull-requests--ouvrir-relire-approuver)
6. [Résoudre un conflit](#6-résoudre-un-conflit)
7. [À partir du bloc C : les PR empilées](#7-à-partir-du-bloc-c--les-pr-empilées)
8. [Mettre sa branche à jour avec `main`](#8-mettre-sa-branche-à-jour-avec-main)
9. [Lire les résultats de GitHub Actions](#9-lire-les-résultats-de-github-actions)
10. [Tags et Releases](#10-tags-et-releases)
11. [Antisèche en ligne de commande](#11-antisèche-en-ligne-de-commande)
12. [Dépannage](#12-dépannage)

---

## 1. Le vocabulaire en 2 minutes

| Mot | Signification |
|---|---|
| **Dépôt** (*repository*) | Le projet et tout son historique. Il existe en plusieurs copies : une sur GitHub (*distante*, appelée `origin`) et une sur chaque ordinateur (*locale*). |
| **Commit** | Une « photo » de vos modifications, avec un message et un **auteur**. |
| **Branche** | Une ligne de développement parallèle. `main` est la branche de référence : le jeu qui marche. |
| **Push / Pull** | Envoyer vos commits vers GitHub / récupérer ceux des autres. |
| **Fetch** | Demander à GitHub les nouveautés (les nouvelles branches, par exemple) sans rien modifier chez vous. |
| **Pull Request (PR)** | Une demande pour fusionner une branche dans une autre. C'est là qu'on discute, qu'on relit et qu'on teste. |
| **Merge** | La fusion de deux branches. |
| **Conflit** | Deux personnes ont modifié **les mêmes lignes** : Git ne sait pas qui a raison, c'est à vous de décider. |
| **Issue** | Un ticket : une fonctionnalité à faire ou un bug. Dans ce projet, chaque bloc commence par une issue de planning. |
| **GitHub Actions** | Des programmes que GitHub lance automatiquement : ici, nos tests. |

## 2. Les règles d'or

1. **On ne travaille jamais directement sur `main`.** De toute façon, la protection de branche l'interdit.
2. **Pull avant de commencer** une séance de travail (`Ctrl+T` dans CLion).
3. **Commit souvent**, par petites étapes qui compilent, avec un message clair.
4. **Push à la fin de chaque séance**, même si ce n'est pas fini : votre travail est alors sauvegardé et visible.
5. **Chacun commite son propre code** depuis son propre compte. L'auteur des commits compte pour l'évaluation.
6. Un conflit n'est pas une catastrophe : c'est une **discussion** entre deux versions. Lisez avant de cliquer.

## 3. Récupérer une branche distante dans CLion

Quand un coéquipier a poussé une branche (par exemple la branche du bloc, `bloc-B`) :

1. `Git → Fetch` : CLion découvre les nouvelles branches.
2. Cliquez sur le **nom de la branche courante** (en haut à gauche, ou en bas à droite selon la version de CLion).
3. Dans **Remote**, choisissez `origin/bloc-B`, puis **Checkout**.
4. CLion crée une branche locale du même nom, qui « suit » la branche distante. Vous êtes dessus.

## 4. Commit et push : bien faire

- **Commit** : `Ctrl+K`. Cochez **uniquement** les fichiers concernés. Ne commitez jamais `cmake-build-debug/` ni `.idea/` (le `.gitignore` s'en charge normalement).
- **Push** : `Ctrl+Shift+K`.
- **Le message** : un verbe à l'infinitif, ce qui change et pourquoi, en une ligne de 70 caractères au plus.

| ❌ Mauvais message | ✅ Bon message |
|---|---|
| `modif` | `Partie 2 : bloquer le joueur contre les bâtiments` |
| `ça marche enfin!!!` | `Corriger la collision quand le joueur va en diagonale` |
| `todo fait` | `Partie 3 : borner la caméra aux limites de la carte` |

Ajoutez `#N` dans le message pour le relier à l'issue n° N : `Partie 1 : déplacement en diagonale (#7)`.

## 5. Pull Requests : ouvrir, relire, approuver

### Ouvrir

Après un push, GitHub affiche souvent un bandeau jaune *« bloc-B had recent pushes — Compare & pull request »*. Cliquez dessus, puis :
- **base :** `main` ← **compare :** `bloc-B` ;
- titre clair ; dans la description, `Closes #7` pour que l'issue se ferme au merge ;
- remplissez la liste de vérification du modèle de PR.

### Relire (*review*)

Relire, c'est **comprendre** le code d'un coéquipier, pas cliquer sur « Approve » les yeux fermés : c'est aussi une excellente préparation à l'oral.

1. Onglet **Files changed**.
2. Survolez une ligne et cliquez sur le **+** bleu pour commenter **cette ligne** : posez une question ou signalez un problème.
3. Bouton **Review changes**, puis :
   - **Comment** : de simples remarques ;
   - **Approve** : « je l'ai lu, je l'ai compris, c'est bon » ;
   - **Request changes** : « il faut corriger avant de merger ».

### Merger

Le bouton **Merge** ne devient vert que si les tests passent **et** qu'un coéquipier a approuvé. L'intégrateur du bloc merge, puis **supprime la branche** (bouton *Delete branch*).

## 6. Résoudre un conflit

Le cas typique : vous mettez votre branche à jour, ou vous mergez une PR, et Git annonce un conflit dans `EQUIPE.md`.

### Ce que Git écrit dans le fichier

```
<<<<<<< HEAD
| Alice | Martin | alice-m | Les jeux de course |
=======
| Bilal | Durand | bdurand | Les jeux de stratégie |
>>>>>>> bilal/equipe
```

- Entre `<<<<<<<` et `=======` : **votre** version.
- Entre `=======` et `>>>>>>>` : **l'autre** version.
- Ici, la bonne résolution est de **garder les deux lignes** et de supprimer les marqueurs.

### Dans CLion

1. CLion ouvre la fenêtre **Conflicts**. Double-cliquez sur le fichier.
2. Trois colonnes : **votre version** (à gauche), **le résultat** (au milieu), **leur version** (à droite).
3. Utilisez les flèches `>>` et `<<` pour faire entrer chaque morceau dans la colonne du milieu, ou éditez-la à la main.
4. Bouton **Apply**, puis commit (`Ctrl+K`) et push.

### Sur GitHub (conflits simples)

Dans la PR, bouton **Resolve conflicts** : éditez le fichier, supprimez les marqueurs, puis **Mark as resolved** et **Commit merge**.

> ⚠️ Après une résolution, **vérifiez que le code compile et que les tests passent**. Un conflit mal résolu donne souvent du code qui ne compile plus.

## 7. Les PR empilées (dès le bloc A)

Au début de chaque bloc, le Scrum Master crée la **branche du bloc** (`bloc-C`) depuis `main`, y active le bloc dans `PROGRESSION.md` et la pousse. Ensuite, **chacun travaille sur sa propre branche** et la fait relire avant de l'intégrer :

```mermaid
flowchart LR
    M[("main")] --> C["bloc-C<br/>(branche du bloc)"]
    C --> A["alice/bloc-C"]
    C --> B["bilal/bloc-C"]
    C --> D["chloe/bloc-C"]
    A -- "PR relue par Bilal" --> C
    B -- "PR relue par Chloé" --> C
    D -- "PR relue par Alice" --> C
    C -- "PR finale : tests verts<br/>+ relue par l'équipe" --> M
```

1. Faites un checkout de la branche du bloc (§ 3), puis **New Branch** depuis celle-ci : `prenom/bloc-C`.
2. Codez votre partie, répondez à vos questions, commitez et poussez.
3. Ouvrez une PR avec **base : `bloc-C`** (et non `main` !) ← **compare : `prenom/bloc-C`**. Ses tests peuvent être rouges : les parties des autres manquent encore.
4. Un coéquipier relit et approuve. Vous mergez dans la branche du bloc.
5. Quand toutes les parties sont intégrées, la PR finale `bloc-C` → `main` doit avoir des tests verts.

💡 Avant d'ouvrir votre PR, intégrez les parties déjà mergées par vos coéquipiers : faites un checkout de votre branche, puis `Git → Merge…` et choisissez `origin/bloc-C`.

## 8. Mettre sa branche à jour avec `main`

Si `main` a avancé (un bug corrigé, par exemple) pendant que vous travaillez :

1. `Git → Fetch`.
2. Sur votre branche : `Git → Merge…` puis choisissez `origin/main`.
3. Résolvez les éventuels conflits (§ 6), puis push.

## 9. Lire les résultats de GitHub Actions

À chaque push sur une PR, l'action **tests** compile la logique et lance les tests.

- Dans la PR, en bas : ✅ (vert), ❌ (rouge) ou 🟡 (en cours).
- Cliquez sur **Details**, puis sur l'étape **Compiler et lancer les tests** : vous voyez la sortie de chaque test, par exemple :

```
=== test_outils ===
  testBornerValeurDansIntervalle
  -> ok
  testBornerValeurTropGrande
    [ECHEC] tests/test_outils.c:31 : borner(150, 0, 100) vaut 0, attendu 100
  -> ECHEC
```

Le message indique **le fichier, la ligne, la valeur obtenue et la valeur attendue**. Lisez le test correspondant pour comprendre ce qu'il vérifie.

## 10. Tags et Releases

Au **jalon de mi-parcours**, posez simplement le tag `v0.5` (Releases → Draft a new release → tag `v0.5`, ou `git tag v0.5` puis `git push origin v0.5`). À la fin de l'étape 4, faites une vraie Release :

1. Sur GitHub : **Releases → Draft a new release**.
2. **Choose a tag** : tapez `v1.0`, puis *Create new tag on publish*, avec pour cible `main`.
3. Titre : `Vice Circuit v1.0` (ou le nom de votre jeu). Rédigez les notes de version : fonctionnalités, contrôles, bonus, bugs connus. Ajoutez une capture d'écran.
4. **Publish release**.

Un tag est une étiquette posée sur un commit précis. C'est l'état du code au tag `v1.0` qui sera évalué.

## 11. Antisèche en ligne de commande

À utiliser dans le terminal de CLion (`Alt+F12`) : c'est utile pour comprendre ce que CLion fait derrière les boutons.

```bash
git status                         # où j'en suis : branche, fichiers modifiés
git fetch                          # récupérer les nouveautés de GitHub (sans rien modifier)
git switch bloc-B                  # aller sur une branche (créée depuis origin si besoin)
git switch -c alice/bloc-B        # créer une branche et y aller
git pull                           # récupérer et intégrer les commits de la branche distante
git add logique/joueur.c           # préparer un fichier pour le commit
git commit -m "Partie 2 : ..."     # créer le commit
git push                           # envoyer sur GitHub (ajouter -u origin <branche> la 1re fois)
git merge origin/main              # intégrer main dans ma branche
git log --oneline --graph --all    # voir l'historique sous forme d'arbre
git blame logique/joueur.c         # qui a écrit chaque ligne ?
```

## 12. Dépannage

| Symptôme | Cause probable | Solution |
|---|---|---|
| `rejected … (fetch first)` au push | Quelqu'un a poussé avant vous. | Pull (`Ctrl+T`), résolvez les conflits éventuels, puis push. |
| `protected branch` au push | Vous êtes sur `main`. | Créez une branche depuis votre état actuel (*New Branch*), puis poussez-la. |
| La branche du bloc n'apparaît pas | CLion ne la connaît pas encore. | `Git → Fetch`. |
| J'ai modifié des fichiers sur la mauvaise branche | — | Avant de commiter : *Git → Uncommitted Changes → Shelve*, changez de branche, puis *Unshelve*. |
| Panique, plus rien ne marche | — | Ne forcez rien (`push --force` est interdit). Demandez au Scrum Master, ou montrez le message d'erreur exact à votre enseignant. |

# 📘 Guide Git et GitHub

> Vous savez déjà commiter et pousser seul sur une branche dans CLion. Ce guide vous apprend à **travailler à plusieurs**.
> Raccourcis pour Windows ; sur Mac, remplacez `Ctrl` par `⌘`.

## 1. Le vocabulaire

| | |
|---|---|
| **Commit** | une « photo » de vos modifications, avec un message et un **auteur** |
| **Branche** | une ligne de travail parallèle ; `main` contient le jeu qui marche |
| **Push / Pull / Fetch** | envoyer vos commits sur GitHub / récupérer ceux des autres / découvrir les nouveautés (branches…) sans rien modifier |
| **Pull Request (PR)** | une demande pour fusionner (intégrer) une branche dans une autre : on y discute, on relit, on teste |
| **Conflit** | deux personnes ont modifié **les mêmes lignes** : c'est à vous de choisir |
| **Issue** | un ticket ; ici, chaque bloc commence par une issue de planning |
| **Tag / Release** | une étiquette posée sur une version (`v1.0`) / cette version publiée sur GitHub, téléchargeable |
| **GitHub Actions** | les programmes que GitHub lance tout seul : nos tests |

## 2. Les règles d'or

1. On ne travaille **jamais** directement sur `main` (la protection l'interdit, de toute façon).
2. **Pull** avant de commencer (`Ctrl+T`), **commit** souvent par petites étapes qui compilent (`Ctrl+K`), **push** à la fin de chaque séance (`Ctrl+Shift+K`).
3. **Chacun commite son propre code, depuis son propre compte** : l'auteur des commits compte pour l'oral.
4. Un bon message de commit dit ce qui change : `Partie 2 : bloquer le héros contre les murs (#7)` plutôt que `modif`. `#7` relie le commit à l'issue n° 7.

## 3. Récupérer une branche dans CLion

Quand un coéquipier a poussé une branche (par exemple la branche du bloc, `bloc-B`) :
1. `Git → Fetch` ;
2. cliquez sur le nom de la branche courante (en haut de la fenêtre) ;
3. dans **Remote**, choisissez `origin/bloc-B`, puis **Checkout**. Vous êtes sur la branche.

## 4. Pull Requests : ouvrir, relire, fusionner

**Ouvrir.** Sur GitHub, le bandeau jaune *Compare & pull request* : **base** la branche où intégrer (`bloc-B` pour une partie, `main` pour la PR finale du bloc) ← **compare** votre branche. Dans la description, `Closes #7` fermera l'issue à la fusion. Pour une partie, ouvrez-la **en brouillon** : flèche à droite du bouton vert → **Create draft pull request**. Les tests tournent, mais personne ne relit encore.

**Déclarer la PR prête.** Quand le travail est fini, que la liste de vérification est cochée et que les tests sont verts : bouton **Ready for review**, en bas de la PR, puis demandez la relecture d'un coéquipier (*Reviewers*, colonne de droite). Vous avez déclaré la PR prête trop tôt ? *Convert to draft* (colonne de droite) la remet en brouillon.

**Relire.** Relire, c'est **comprendre** le code d'un coéquipier, et c'est la meilleure préparation à l'oral. Onglet *Files changed* : cliquez sur le **+** d'une ligne pour poser une question. Puis bouton vert **Submit review**, en haut à droite : choisissez *Approve* (« je l'ai lu et compris ») ou *Request changes* (« il faut modifier quelque chose »), puis validez avec **Submit review**.

**Traiter les modifications demandées.** Le relecteur a choisi *Request changes* ? On ne crée **pas** de nouvelle PR : on continue sur la même branche, et la PR se met à jour toute seule.

1. Lisez ses commentaires sur GitHub : onglet *Conversation*, ou *Files changed* pour ceux qui portent sur une ligne.
2. Dans CLion, placez-vous sur **la branche de la PR** (son nom est affiché en haut à gauche de la fenêtre), modifiez le code, vérifiez qu'il compile et que les tests passent.
3. Commitez (`Ctrl+K`, sur Mac `⌘ K`) puis poussez (`Ctrl+Shift+K`, sur Mac `⌘ ⇧ K`). Sur GitHub, votre commit apparaît dans la PR et les tests se relancent.
4. Répondez à chaque commentaire (« corrigé dans le dernier commit », ou une question si vous n'êtes pas d'accord), puis cliquez sur **Resolve conversation**.
5. Colonne de droite, rubrique *Reviewers* : cliquez sur l'icône 🔄 à côté du nom du relecteur (*Re-request review*). Il relit vos changements, puis approuve.

> [!TIP]
> Vous pouvez aussi lire et traiter les commentaires **dans CLion** : *View → Tool Windows → Pull Requests* (connectez d'abord votre compte GitHub dans *Settings → Version Control → GitHub*). Ouvrez la PR : les commentaires du relecteur s'affichent à côté des lignes concernées, et vous pouvez y répondre sans quitter CLion.

**Fusionner.** Le bouton *Merge* ne devient vert que si les tests passent **et** qu'un coéquipier a approuvé. Supprimez ensuite la branche (*Delete branch*).

**« Merging is blocked » ?** Une règle de protection de `main` n'est pas encore remplie. GitHub dit laquelle juste en dessous, dans le cadre de fusion en bas de la PR :

| Ce qui est écrit | Pourquoi | Que faire |
|---|---|---|
| *Review required* / *At least 1 approving review is required* | Personne n'a encore approuvé, ou un nouveau commit (une correction, une résolution de conflit) a annulé l'approbation. | Un coéquipier, **pas l'auteur**, approuve : *Files changed* → **Submit review** → *Approve* → **Submit review**. |
| Le même message, alors qu'un coéquipier vient d'approuver | Ce coéquipier a lui-même poussé le dernier commit (en résolvant le conflit, par exemple) : on n'approuve pas son propre commit. | Un **autre** membre approuve. |
| *Required status check "tests" is expected* ou *in progress* | Les tests de GitHub tournent encore sur le dernier commit (1 à 2 minutes). | Attendez ✅ **tests**, puis rechargez la page. |
| *Some checks were not successful* (❌ **tests**) | Les tests échouent, par exemple à cause d'un marqueur de conflit `<<<<<<<` oublié dans un fichier `.c`. | *Details* à côté de ❌ pour lire l'erreur ; corrigez sur la branche et poussez. |
| *This branch is out-of-date with the base branch* | `main` a avancé depuis votre dernier commit, et le dépôt exige une branche à jour. | Bouton **Update branch**, attendez les tests, puis fusionnez. |

**Les tests.** En bas de la PR : ✅, ❌ ou 🟡. Cliquez sur *Details* pour lire la sortie, par exemple :
```
  testBornerValeurTropGrande
    [ECHEC] tests/test_outils.c:31 : borner(150, 0, 100) vaut 0, attendu 100
```
Le fichier, la ligne, la valeur obtenue et la valeur attendue : lisez le test pour comprendre ce qu'il vérifie.

## 5. Résoudre un conflit

Git écrit les deux versions dans le fichier :
```
<<<<<<< HEAD
| Alice | Martin | alice-m | collisions, règles du jeu |
=======
| Toto | Tata | ttata | déplacements, hasard |
>>>>>>> toto/equipe
```
Au-dessus de `=======`, **votre** version ; en dessous, **l'autre**. Ici, on garde les deux lignes et on efface les marqueurs.

### Dans CLion (recommandé)

Exemple : la PR d'Alice a été fusionnée dans `main`, et votre PR (branche `toto/equipe`) affiche maintenant *This branch has conflicts*. Il faut faire entrer la nouvelle version de `main` dans votre branche, et décider vous-même à l'endroit où les deux se contredisent.

1. **Placez-vous sur votre branche** : le nom de la branche en haut à gauche de la fenêtre doit être `toto/equipe`. Commitez d'abord tout ce qui est en cours (`Ctrl+K`).
2. **Récupérez la dernière version de GitHub** : `Git → Fetch`.
3. **Fusionnez `main` dans votre branche** : cliquez sur le nom de la branche → dans **Remote**, `origin/main` → **Merge 'origin/main' into 'toto/equipe'**.
4. **La fenêtre *Conflicts* s'ouvre** avec la liste des fichiers en conflit (ici `EQUIPE.md`). Trois boutons :
   - **Accept Yours** garde toute votre version et jette celle de `main` (ici, la ligne d'Alice disparaîtrait) ;
   - **Accept Theirs** garde toute la version de `main` et jette la vôtre ;
   - **Merge…** ouvre l'outil de fusion, pour choisir morceau par morceau. **C'est presque toujours lui qu'il faut.**
5. **Dans l'outil de fusion**, trois colonnes :
   - à gauche, **votre version** (*Your version*, votre branche) ;
   - à droite, **leur version** (*Changes from origin/main*) ;
   - au milieu, **le résultat**, ce qui sera enregistré.

   Les morceaux en conflit sont en rouge. Pour chacun, cliquez sur `>>` (à gauche) pour faire entrer votre morceau dans le résultat, et sur `<<` (à droite) pour faire entrer le leur. Ici, on veut **les deux lignes** : cliquez sur les deux flèches. Le morceau devient vert. Vous pouvez aussi écrire directement dans la colonne du milieu.
6. Quand il n'y a plus de rouge : **Apply** (en bas à droite). CLion demande s'il doit enregistrer et terminer la fusion : acceptez.
7. **Vérifiez** que le fichier est correct (ici, l'aperçu du tableau Markdown ; pour du code, compilez et lancez les tests).
8. **Commitez** (`Ctrl+K`) : CLion propose déjà un message, *Merge remote-tracking branch 'origin/main' into toto/equipe*. Puis **poussez** (`Ctrl+Shift+K`).

Sur GitHub, la PR n'affiche plus de conflit, les tests se relancent, et un coéquipier peut l'approuver puis la fusionner.

> [!TIP]
> **Vous vous êtes trompé pendant la fusion ?** Tant que vous n'avez pas commité : cliquez sur le nom de la branche → **Abort Merge**. Tout revient comme avant l'étape 3.

> [!NOTE]
> **Un conflit peut aussi apparaître quand vous mettez à jour votre branche** (`Ctrl+T`), si un coéquipier a poussé sur la même branche : c'est la même fenêtre *Conflicts*, et la même méthode.

> [!WARNING]
> **Dans du code**, ne choisissez pas un côté au hasard : lisez les deux versions, comprenez ce que chacune voulait faire, et gardez les deux intentions. En cas de doute, appelez le coéquipier qui a écrit l'autre version.

### Sur GitHub (conflits simples)

Dans la PR, bouton **Resolve conflicts** : GitHub affiche le fichier avec les marqueurs. Gardez ce qu'il faut, effacez les lignes `<<<<<<<`, `=======` et `>>>>>>>`, puis **Mark as resolved** → **Commit merge**.

> [!IMPORTANT]
> Après un conflit, vérifiez toujours que le code compile et que les tests passent.

## 6. À plusieurs sur un bloc

Au début du bloc, le rédacteur crée la **branche du bloc** (`bloc-C`) depuis `main`, y ajoute la lettre du bloc dans `PROGRESSION.md` et la pousse. Ensuite, **chacun travaille sur sa propre branche** :

1. récupérez la branche du bloc ([§ 3](#3-récupérer-une-branche-dans-clion)), puis, depuis celle-ci, *New Branch* : `prenom/bloc-C` ;
2. codez votre partie, commitez, poussez ;
3. ouvrez une PR **en brouillon** avec **base : `bloc-C`** (pas `main` !) ; ses tests peuvent être rouges tant que les parties des autres manquent ;
4. quand votre partie est finie : **Ready for review**, puis un coéquipier relit et approuve ; vous fusionnez dans `bloc-C` ;
5. quand toutes les parties y sont, l'intégrateur ouvre la PR `bloc-C` → `main`, qui doit avoir des tests verts.

Pour récupérer les parties déjà fusionnées (ou un correctif de `main`) : sur votre branche, `Git → Merge…` puis choisissez `origin/bloc-C` (ou `origin/main`).

## 7. Tags et Release

- **Jalon (fin de la semaine 2)** : *Releases → Draft a new release*, tag `v0.5`, cible `main`, *Publish*.
- **Date finale** : même chose avec le tag `v1.0`, un titre, des notes de version (fonctionnalités, commandes, bugs connus) et une capture d'écran. 

> [!IMPORTANT]
> **C'est l'état du code au tag `v1.0` qui est évalué.**

## 8. Dépannage

| Symptôme | Solution |
|---|---|
| `rejected … (fetch first)` au push | Quelqu'un a poussé avant vous : pull (`Ctrl+T`), réglez les conflits, puis push. |
| `protected branch` au push | Vous êtes sur `main` : créez une branche (*New Branch*) et poussez-la. |
| La branche du bloc n'apparaît pas | `Git → Fetch`. |
| J'ai modifié des fichiers sur la mauvaise branche | Avant de commiter : *Git → Uncommitted Changes → Shelve*, changez de branche, puis *Unshelve*. |
| Plus rien ne marche | Ne forcez rien (`push --force` est interdit) : demandez à un coéquipier, ou montrez le message exact à votre enseignant. |

En ligne de commande (terminal de CLion, `Alt+F12`) : `git status`, `git log --oneline --graph --all`, `git blame logique/joueur.c` (qui a écrit chaque ligne ?).

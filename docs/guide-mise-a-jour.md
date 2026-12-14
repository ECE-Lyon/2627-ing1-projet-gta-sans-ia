# Récupérer une mise à jour du sujet

Votre dépôt est une **copie** du dépôt du sujet, faite le jour où vous avez cliqué sur *Use this template*. Quand votre enseignant corrige le sujet ensuite (un problème de compilation, par exemple), votre copie ne reçoit **pas** la correction toute seule. Et comme elle ne partage pas l'historique du sujet, on ne peut pas simplement « fusionner » le sujet dans votre dépôt : on récupère les fichiers corrigés **un par un**.

Ce guide explique comment faire, puis liste les mises à jour du sujet ([§ 5](#5-les-mises-à-jour-du-sujet)) : à chaque fois, quels fichiers récupérer, et qui doit le faire.

> [!IMPORTANT]
> **Ne récupérez que les fichiers indiqués au [§ 5](#5-les-mises-à-jour-du-sujet).** N'écrasez jamais vos propres fichiers : votre code dans `logique/`, vos réponses dans `reponses/`, `EQUIPE.md`, `SCRUM.md`, `PROGRESSION.md`…

## 1. Avant de commencer

- Un seul membre fait la mise à jour, pendant que les autres regardent (ou en appel vidéo) ; les autres la récupéreront à la fin ([§ 4](#4-après-la-mise-à-jour)).
- Comme pour tout changement, on travaille **sur une branche** (une copie de `main` où l'on modifie sans risque), puis on passe par une **Pull Request** (PR : la demande d'intégrer la branche dans `main`), relue par un coéquipier.
- Dans CLion, revenez sur `main` et mettez-la à jour (`Ctrl+T`, sur Mac `⌘ T`), puis créez une branche : nom de la branche en haut à gauche → **New Branch…** → `prenom/maj-sujet` → **Create**.

## 2. Méthode A : par le site GitHub (un ou deux fichiers)

C'est la plus simple quand il y a peu de fichiers.

1. Ouvrez le fichier dans le **dépôt du sujet** : [`2627-ing1-projet-gta-sans-ia`](https://github.com/ECE-Lyon/2627-ing1-projet-gta-sans-ia) (par exemple `CMakeLists.txt`).
2. En haut à droite du fichier, cliquez sur l'icône **Download raw file** (une flèche vers le bas).
3. Remplacez le fichier de votre projet par celui que vous venez de télécharger : **même nom, même dossier**. (Ou ouvrez les deux dans un éditeur, et copiez-collez tout le contenu.)
4. Dans CLion, `Ctrl+K` (sur Mac `⌘ K`) : double-cliquez sur le fichier pour voir les différences avec votre version. Elles doivent correspondre à la mise à jour, et à rien d'autre.
5. Pour **supprimer** un fichier demandé par la mise à jour : clic droit dessus dans CLion → **Delete**.

Passez ensuite au [§ 4](#4-après-la-mise-à-jour).

## 3. Méthode B : avec Git (plusieurs fichiers)

Plus rapide quand il y a plusieurs fichiers. On ouvre le **terminal** de CLion (en bas de la fenêtre, ou `Alt+F12` ; sur Mac `⌥ F12`) : c'est une fenêtre où l'on tape des commandes.

**La première fois seulement**, ajoutez le dépôt du sujet comme **remote** (une adresse de dépôt que Git connaît, en plus de `origin`, le vôtre), sous le nom `sujet` :

```
git remote add sujet https://github.com/ECE-Lyon/2627-ing1-projet-gta-sans-ia.git
```

**À chaque mise à jour :**

1. Téléchargez la dernière version du sujet (sans rien changer à vos fichiers) :
   ```
   git fetch sujet
   ```
2. Récupérez chaque fichier indiqué au [§ 5](#5-les-mises-à-jour-du-sujet), un par commande. Par exemple :
   ```
   git checkout sujet/main -- CMakeLists.txt
   ```
   `sujet/main` désigne la branche `main` du sujet ; les deux tirets `--` séparent ce nom de celui du fichier. Le fichier de votre projet est remplacé par celui du sujet.
3. Pour **supprimer** un fichier demandé par la mise à jour :
   ```
   git rm assets/polices/bangers-14.png
   ```
4. Vérifiez ce qui a changé :
   ```
   git status
   git diff --staged
   ```
   (Appuyez sur `q` pour quitter l'affichage des différences.)

> [!TIP]
> Pour voir, **avant** de le récupérer, en quoi un fichier du sujet diffère du vôtre : `git diff HEAD sujet/main -- moteur/jeu.c`.

## 4. Après la mise à jour

1. Si `CMakeLists.txt` a changé : *File → Reload CMake Project* (avec Internet). Le premier chargement peut reprendre quelques minutes, le temps de recompiler Allegro. Si le [§ 5](#5-les-mises-à-jour-du-sujet) le demande, supprimez d'abord le dossier `cmake-build-debug`.
2. Vérifiez que tout marche : lancez **`viceCircuit`**, puis les tests de vos blocs déjà faits (configurations `test_…`).
3. Commitez (`Ctrl+K`), avec un message comme « Mise à jour du sujet du 11 décembre », puis **Commit and Push**.
4. Sur GitHub, ouvrez une PR vers `main`. Dans sa description, effacez le modèle et écrivez la mise à jour récupérée (« CMakeLists.txt du sujet du 11 décembre »). Un coéquipier relit et approuve, puis fusionnez.
5. **Chaque membre** revient ensuite sur `main` et la met à jour (`Ctrl+T`, sur Mac `⌘ T`). S'il a une branche en cours, il y intègre `main` ([guide Git, § 6](guide-git.md#6-à-plusieurs-sur-un-bloc)).

## 5. Les mises à jour du sujet

| Date | Ce que ça corrige | Fichiers | Qui ? |
|---|---|---|---|
| 11 décembre 2026 | **Mac** : le jeu s'arrête avec « impossible de charger les polices » (Allegro compilé sans libpng, la bibliothèque qui lit les PNG). **Windows** : message clair si CLion utilise un MinGW trop ancien (« Windows port requires DirectInput » devient « Compilateur trop ancien »). | `CMakeLists.txt` | **Toutes les équipes.** Ensuite, rechargez CMake : Allegro se recompile tout seul. Sous Windows, si CMake affiche « Compilateur trop ancien », la mise à jour ne suffit pas : suivez la FAQ du README (« La compilation d'Allegro a échoué ») pour choisir le MinGW fourni avec CLion. |
| 14 décembre 2026 | **Windows** : le jeu s'arrête avec « impossible de charger les polices » ou une image (Allegro compilé sans lecteur de PNG : GDI+, celui de Windows, n'est pas trouvé avec MinGW). `CMakeLists.txt` compile maintenant libpng (et zlib) sous Windows aussi. | `CMakeLists.txt` | **Toutes les équipes**, indispensable sous Windows. Ensuite, rechargez CMake : Allegro se recompile tout seul (quelques minutes). Elle remplace celle du 11 décembre pour ce fichier. |
| 11 décembre 2026 | Les polices du jeu sont lues directement depuis le fichier `Bangers-Regular.ttf`, à n'importe quelle taille, au lieu d'images. | `moteur/jeu.c`, `.github/workflows/tests.yml`, `.github/scripts/verifier.sh` ; à supprimer : `assets/polices/bangers-14.png`, `bangers-26.png`, `bangers-40.png`, `bangers-72.png`, `generer_polices_bitmap.py` | **Facultatif** : vos polices images fonctionnent avec le nouveau `CMakeLists.txt`. Récupérez d'abord la mise à jour précédente. Vous n'avez pas modifié le moteur : vous pouvez remplacer `moteur/jeu.c` sans crainte. |

> [!NOTE]
> Une erreur, un doute ? Ouvrez une issue avec le modèle « Bug » en collant le message complet, ou montrez-le à votre enseignant.

# 🌴 Vice Circuit — projet C en équipe, version sans IA (ING1 2026-2027)

![Vice Circuit](docs/images/vice-circuit.jpg)

> **Un jeu en 2D vu du dessus, inspiré des premiers *GTA*, dans une grande ville qui ressemble à Lyon**, en C avec Allegro 5.
> **Équipes de 3 à 5. Durée : 4 semaines, environ 10 h par personne et par semaine (40 h au maximum).**
> **Évaluation : soutenance d'équipe, notée à 100 % sur votre compréhension** ([§ 9](#9-évaluation)).

| À garder sous la main | |
|---|---|
| 📄 [Le sujet en PDF](docs/sujet.pdf) | ce README et toutes les annexes, à télécharger ou à imprimer |
| 📘 [Guide Git](docs/guide-git.md) | travailler à plusieurs sur le même code |
| 📝 [Guide Markdown](docs/guide-markdown.md) | mettre en forme un fichier `.md`, une issue, un commentaire |
| 🔄 [Mettre à jour votre dépôt](docs/guide-mise-a-jour.md) | récupérer une correction du sujet, quand votre dépôt est déjà créé |
| 💡 [Les indices](docs/indices/) | 3 indices par partie, à ouvrir un par un |
| 🏃 [SCRUM.md](SCRUM.md) | le suivi de l'équipe : rôles, réunions |
| 📈 [PROGRESSION.md](PROGRESSION.md) | les blocs commencés (et donc testés sur GitHub) |
| 🔤 [NOTIONS.md](NOTIONS.md) | les notions de C utilisées dans le projet |
| ⚙️ [moteur/README.md](moteur/README.md) | la partie graphique, déjà écrite |

> [!IMPORTANT]
> **Avant de commencer, lisez tous les fichiers `.md` du dépôt**, c'est fortement recommandé : ce README, les guides du dossier `docs/`, `EQUIPE.md`, `SCRUM.md`, `PROGRESSION.md`, `NOTIONS.md` et `moteur/README.md` (les indices de `docs/indices/` attendront que vous soyez bloqués). Ils répondent à la plupart de vos questions. Ils sont tous réunis dans [le PDF du sujet](docs/sujet.pdf).

> [!TIP]
> **Les petits triangles ▸ cachent de l'aide.** Sur GitHub, cliquez sur une ligne précédée d'un triangle ▸ pour la déplier : exemples, explications pas à pas, réponses de la FAQ… Le triangle devient ▾ ; cliquez à nouveau pour replier.

![1. Le principe](docs/images/bandeaux/01-principe.jpg)

## 1. Le principe

***Vice Circuit* est presque fini, mais la ville est en panne.** La fenêtre, les menus, les images, le plan de la ville, la caméra qui tourne, l'affichage à l'écran, la poursuite par la police… tout est écrit. Mais **35 parties** du code de la logique du jeu (59 fonctions) ont été vidées : à leur place, il reste un corps provisoire qui ne fait presque rien, et une **spécification** marquée `TODO(etudiant)`.

Lancez le jeu : rien ne bouge. Chaque bloc que vous terminez remet une partie de la ville en marche : le bloc B fait marcher le héros, le bloc C démarre les voitures, le bloc D anime les rues…

Pour chaque partie, vous avez :
- une **spécification**, au-dessus de la fonction : ce qu'elle reçoit, ce qu'elle renvoie, des exemples, des pistes ;
- des **tests** (de petits programmes qui vérifient automatiquement vos fonctions) : ils échouent tant que la partie n'est pas faite et passent quand elle est juste ;
- **3 indices gradués** dans [`docs/indices/`](docs/indices/), à n'ouvrir qu'en cas de blocage ;
- **3 questions de compréhension** dans [`reponses/`](reponses/), auxquelles vous répondez par écrit.

Le travail se fait sur GitHub, comme en entreprise : une **issue** (un ticket) pour organiser chaque bloc, des **branches** (des copies du code où l'on travaille sans toucher à `main`, la version qui marche), et des **Pull Requests** (**PR** : la demande d'intégrer une branche dans une autre, où un coéquipier relit le code avant qu'il entre).

### Les règles : pas d'IA pour le code

- ❌ **Aucune IA n'écrit, ne complète ni ne corrige le code du projet** : ni ChatGPT, ni Claude, ni Copilot, ni l'IA de CLion. **Désactivez l'IA de CLion** dès la semaine 1 ([§ 6, étape 4](#étape-4--couper-lia-de-clion-chacun)).
- ✅ Vous pouvez utiliser une IA **comme un manuel**, pour une notion générale du cours (« qu'est-ce qu'un pointeur ? »), **sans jamais lui montrer le code du projet ni lui demander de code**. Indiquez-le dans la rubrique « Aide utilisée » de votre Pull Request : quelle IA, et pour quelle notion.
- ✅ Vos aides, dans l'ordre : la spécification et les tests, puis les [indices](docs/indices/) niveau par niveau, puis un coéquipier, puis votre enseignant.
- ❌ Personne ne code la partie d'un autre (aider, c'est poser des questions), et personne ne modifie les tests, le code fourni ni `.github/`.
- Chaque ligne a un auteur, que Git retrouve (`git blame`) : à l'oral, on vous interroge d'abord sur les vôtres.

> [!NOTE]
> Pourquoi ? Parce que l'oral porte à 100 % sur votre compréhension : une ligne que vous n'avez pas écrite est une ligne que vous ne saurez pas expliquer. Il existe aussi une version de ce projet **avec IA**, où Claude sert de tuteur : [`2627-ing1-projet-gta`](https://github.com/ECE-Lyon/2627-ing1-projet-gta). C'est à votre équipe de choisir entre les deux, avant de créer votre dépôt (la version avec IA demande un compte Claude payant dans l'équipe).

![2. Le jeu](docs/images/bandeaux/02-jeu.jpg)

## 2. Le jeu

Volt, petit escroc au grand cœur, sort du **campus ECE** et parcourt *Vice Circuit*, une ville qui ressemble beaucoup à Lyon : la Presqu'île et Bellecour, le Vieux Lyon et Fourvière, la Croix-Rousse, la Part-Dieu, la Tête d'Or, Confluence… Il « emprunte » des voitures, décroche les cabines téléphoniques qui sonnent pour obtenir des missions (récupérer une mallette, livrer une voiture au receleur), et sème la police à coups de pistolet à peinture.

**La caméra tourne avec le héros** : il (ou sa voiture) regarde toujours vers le haut de l'écran, c'est la ville qui tourne. Par-dessus, l'**affichage à l'écran** (le **HUD**, de l'anglais *head-up display*, comme les instruments projetés sur le pare-brise d'un avion) ne tourne pas : il donne le temps, l'argent, les étoiles, le quartier et une mini-carte.

| Touche | Action |
|---|---|
| ↑ / ↓ | avancer / reculer (en voiture : accélérer / freiner, puis reculer) |
| ← / → | tourner |
| E | monter dans un véhicule, en descendre |
| F | pistolet à peinture |
| Espace | pause et plan de la ville — Échap : menu |

**Le cadre.** Ton de dessin animé : personne n'est blessé (un passant touché est éclaboussé ou voit des étoiles, une voiture de police aveuglée par la peinture zigzague). Ni arme réaliste, ni sang, ni drogue, ni alcool, ni moquerie visant un groupe, ni nom ou logo d'un autre jeu, film ou marque. En cas de doute, demandez à votre enseignant.

![3. Votre univers](docs/images/bandeaux/03-univers.jpg)

## 3. Votre univers

Par défaut, votre jeu est *Vice Circuit*, avec Volt et sa police cartoon. Vous pouvez le garder tel quel : c'est le plus rapide. Vous pouvez aussi lui donner **votre** touche : c'est plus motivant, et à l'oral vous expliquerez vos choix.

**La règle : la mécanique et le plan sont imposés, l'habillage est libre.** Les spécifications et les tests sont les mêmes pour toutes les équipes, et les tests s'appuient sur le plan de Lyon : on ne change donc ni les règles du jeu, ni la ville. En revanche, vous pouvez changer :

| | Comment |
|---|---|
| **Le nom du jeu et son slogan** | `NOM_DU_JEU` et `SLOGAN_DU_JEU`, dans `logique/parametres.h` |
| **Les textes à l'écran** | certaines phrases affichées pendant la partie sont écrites par **vous**, dans vos parties : la consigne en bas de l'écran (bloc E, partie 4) et quelques messages (blocs E, F et G). Les mots sont libres : écrivez-les dans le ton de votre univers. Seule contrainte : garder les informations que demande la spécification de la partie (par exemple, la consigne d'une mission voiture doit nommer le modèle de voiture demandé) |
| **Les noms des lieux** | les quartiers et les monuments affichés sont dans `moteur/lieux.c` : vous pouvez les renommer (sans toucher aux numéros de lignes et de colonnes) |
| **Les images** | remplacez des fichiers de `assets/images/` en gardant le même nom et la même taille ([détails](assets/images/LISEZMOI.md)) |

**Comment faire :** en semaine 1, discutez-en un quart d'heure. Faites ensuite les changements (nom du jeu, lieux, images) sur une branche, et ouvrez une PR. Dans sa description, présentez votre univers en quelques lignes : le héros, le ton, ce que vous avez changé et où. Ajoutez votre enseignant comme relecteur (*Reviewers*, colonne de droite de la PR) : il valide votre univers avant la fusion. Les textes écrits dans vos parties seront relus avec elles, à chaque bloc.

> [!WARNING]
> **Décidez tôt, et gardez du temps pour le code.** L'oral porte sur le code, pas sur les images.

![4. Ce que vous allez apprendre](docs/images/bandeaux/04-apprendre.jpg)

## 4. Ce que vous allez apprendre

| | |
|---|---|
| **Le C** | écrire des **fonctions** (paramètres, valeur de retour, pointeurs en paramètre) ; structures, tableaux 1D et 2D ; **chaînes de caractères** (textes du HUD, `snprintf`) ; `switch`, `enum`, le hasard, `math.h` ; un programme en plusieurs fichiers |
| **Lire et tester du code** | comprendre un projet de 4 500 lignes écrit par d'autres, retrouver où une fonction est appelée, respecter une spécification, lire un test et comprendre pourquoi il échoue |
| **Git et GitHub** | branches, commits, PR, relectures, conflits (deux personnes ont modifié les mêmes lignes), GitHub Actions (les tests que GitHub lance tout seul), tags |
| **Le travail en équipe** | Scrum allégé (une méthode où l'on avance par petites étapes) : planning, rôles tournants, revue, rétrospective (ce qui a marché, ce qui a coincé) |

![5. Les 4 semaines](docs/images/bandeaux/05-semaines.jpg)

## 5. Les 4 semaines

| Semaine | Blocs | À la fin, dans le jeu |
|---|---|---|
| **1** | mise en route (≈ 3 h) · **A** la boîte à outils · **B** le héros à pied | le héros marche dans la ville, la caméra tourne avec lui |
| **2** | **C** en voiture ! · **D** une ville vivante | on conduit ; trafic, feux et passants — 🚩 **jalon : tag `v0.5`** (une étiquette posée sur une version du code) |
| **3** | **E** les missions · **F** recherché ! | cabines, missions, chrono ; étoiles, police, scores |
| **4** | **G** le pistolet à peinture · préparation de l'oral | 🏁 **date finale : tag `v1.0`** et Release (la version publiée sur GitHub) |

Un **bloc** = une fonctionnalité = une issue = **une partie par membre**, de 2 à 3 h. Une semaine, c'est donc deux parties, leurs questions, deux relectures et deux courtes réunions. Le jalon et la date finale sont fixés par votre enseignant ; entre les deux, vous pouvez aller plus vite.

> [!TIP]
> Fini en avance ? Inventez un bloc « aller plus loin » ([§ 8](#aller-plus-loin)).

![6. Semaine 1 : la mise en route](docs/images/bandeaux/06-mise-en-route.jpg)

## 6. Semaine 1 : la mise en route

> [!IMPORTANT]
> Comptez environ 3 h. Faites ces étapes **dans l'ordre et ensemble** (dans la même salle ou en appel vidéo). Les étapes 1 et 2 sont faites par **un seul membre** pendant que les autres regardent : tout le monde doit comprendre comment le dépôt est réglé.

### Étape 1 — Créer le dépôt de l'équipe (un membre)

Un **dépôt** (*repository*) est le projet sur GitHub : le code et tout son historique. Celui-ci est un **modèle** : vous allez en faire une copie pour votre équipe.

1. En haut de cette page, cliquez sur le bouton vert **Use this template** → **Create a new repository**.
2. *Owner* : `ECE-Lyon` (s'il n'est pas proposé, demandez à votre enseignant de vous ajouter à l'organisation). *Repository name* : `2627-ing1-gta-equipe-XX`, avec votre numéro d'équipe. Choisissez **Private**. Laissez *Include all branches* décoché. Cliquez sur **Create repository**.
3. Dans votre nouveau dépôt : onglet **Settings** → **Collaborators and teams** → **Add people**. Ajoutez chaque membre avec le rôle **Write**, et votre enseignant avec le rôle **Admin**. Chacun accepte l'invitation reçue par e-mail.
4. Envoyez le lien du dépôt à votre enseignant.

### Étape 2 — Protéger la branche `main` (un membre)

Une **branche** est une ligne de travail parallèle. `main` est la branche principale : elle doit toujours contenir un jeu qui compile et dont les tests passent. Chacun travaillera donc sur **sa propre branche**, puis demandera à l'intégrer par une **Pull Request** (PR), qu'un coéquipier relira. Une **ruleset** (un ensemble de règles) oblige tout le monde à passer par ce circuit, même par erreur.

1. Onglet **Settings** → dans le menu de gauche, **Rulesets** → **Rulesets** → **New ruleset** → **New branch ruleset**.
2. *Ruleset name* : `Protéger main`. *Enforcement status* : **Active**.
3. *Bypass list* : laissez-la vide (personne ne peut contourner les règles).
4. *Target branches* : **Add target** → **Include default branch** (la branche par défaut, c'est `main`).
5. Dans *Branch rules*, cochez (ou laissez cochées) :
   - **Restrict deletions** : personne ne peut supprimer `main` ;
   - **Require a pull request before merging** : on ne modifie `main` que par une PR. Dans les options qui apparaissent, mettez *Required approvals* à **1** : un coéquipier doit approuver (on ne peut pas approuver sa propre PR) ;
   - **Require status checks to pass** : une PR ne peut être fusionnée que si les tests passent. Cliquez sur **Add checks**, tapez `tests` et choisissez-le, en laissant *Any source* à droite ;
   - **Block force pushes** : personne ne peut réécrire l'historique de `main`.
6. Tout en bas : **Create**.

### Étape 3 — Récupérer le projet dans CLion (chacun)

1. Sur la page du dépôt, bouton vert **Code** → copiez l'adresse **HTTPS**.
2. Dans CLion : **File → New → Project from Version Control**, collez l'adresse, puis **Clone**. Si CLion le demande, connectez-vous à GitHub (*Log In via GitHub*).
3. Au premier chargement, CMake (l'outil qui prépare la compilation) télécharge et compile Allegro : quelques minutes, avec Internet.
4. En haut de la fenêtre, choisissez **`viceCircuit`** dans la liste déroulante et cliquez sur ▶ : le menu s'affiche, mais la partie ne bouge pas, c'est normal. Choisissez ensuite **`test_carte`** et lancez-le : ces tests portent sur du code fourni, ils passent déjà. Lancez enfin **`test_outils`** : ils échouent, c'est votre premier travail.
5. Lisez `main.c`, la fonction `mettreAJourPartie` de `logique/partie.c` et [`moteur/README.md`](moteur/README.md) : c'est là que tout se joue, image après image.

### Étape 4 — Couper l'IA de CLion (chacun)

1. *Settings* (`Ctrl+Alt+S` ; sur Mac `⌘ ,`) → *Plugins* → onglet *Installed* : décochez **AI Assistant**, **Junie** et **Full Line Code Completion** (et *GitHub Copilot* ou tout autre plugin d'IA, si vous en avez installé un), puis redémarrez CLion.
2. Vérifiez : dans *Settings*, tapez `inline` dans la recherche (*Editor → General → Code Completion → Inline*, ou *Inline Completion* dans les versions plus anciennes) : aucune complétion par modèle de langage ne doit être cochée. En tapant du code, plus aucune suggestion grise ne doit apparaître en fin de ligne.
3. Le fichier vide `.noai`, à la racine du dépôt, coupe aussi l'AI Assistant de JetBrains pour ce projet : ne le supprimez pas.

### Étape 5 — Votre première branche, votre première PR, votre premier conflit (chacun)

Chacun ajoute sa ligne dans [`EQUIPE.md`](EQUIPE.md), sur sa propre branche. Tout le monde écrit au même endroit (la fin du tableau) : Git ne saura pas quelle ligne mettre en premier. C'est un **conflit**, et il est voulu : vous apprenez à le résoudre maintenant, sur un fichier sans risque.

1. Dans CLion, cliquez sur le nom de la branche, en haut à gauche de la fenêtre (`main`) → **New Branch…** → nommez-la `prenom/equipe` (votre prénom, sans accent ni espace) → **Create**. Vous êtes maintenant sur votre branche : `main` n'est pas modifiée.
2. Ouvrez `EQUIPE.md` et ajoutez votre ligne au tableau : prénom, nom, login GitHub exact, et les 2 types de parties que vous aimeriez coder (déplacements, collisions, hasard, règles du jeu, affichage). Ce fichier est écrit en **[Markdown](docs/guide-markdown.md)**, un format de texte simple que GitHub met en forme.

   <details>
   <summary>Comment écrire une ligne dans un tableau Markdown ?</summary>

   - chaque ligne du tableau est une ligne du fichier, qui commence et finit par une barre verticale `|` (`Alt Gr + 6` sous Windows, `⌥ + ⇧ + L` sur Mac) ;
   - les cases sont séparées par des `|`, et il en faut autant que dans la ligne des titres (ici 4) ;
   - la ligne `|---|---|---|---|` sépare les titres du contenu : ne la touchez pas ;
   - ajoutez votre ligne **juste sous la dernière ligne du tableau**, sans ligne vide entre les deux (une ligne vide coupe le tableau).

   ```
   | Prénom | Nom | Login GitHub | Ce que j'aimerais coder |
   |---|---|---|---|
   | Toto | Tata | ttata | déplacements, hasard |
   ```
   Pour voir le résultat, cliquez sur l'icône d'aperçu en haut à droite de l'éditeur de CLion (*Preview*).

   </details>

3. `Ctrl+K` (sur Mac `⌘ K`) : cochez `EQUIPE.md`, écrivez un message (« Ajout de Toto dans EQUIPE.md »), puis **Commit and Push…** → **Push**.
4. Sur GitHub, un bandeau jaune propose **Compare & pull request** : cliquez dessus. Vérifiez *base : `main`* ← *compare : `prenom/equipe`*. Remplissez ensuite le formulaire :
   - **le titre** : ce que fait la PR, par exemple « Ajout de Toto dans EQUIPE.md » ;
   - **la description** : GitHub la pré-remplit avec le **modèle de PR** du dépôt (bloc et partie, vérifications, aide utilisée). C'est ce modèle que vous remplirez **pour chaque partie**, à chaque bloc. Pour cette petite PR, il ne sert pas : **effacez-le entièrement** et écrivez une phrase, par exemple « J'ajoute ma ligne dans le tableau de l'équipe. » ;
   - cliquez sur **Create pull request**.
5. Un coéquipier ouvre la PR → onglet **Files changed**, vérifie le code proposé, puis, si tout est bon, valide avec le bouton vert **Submit review**. Cette **relecture** est la dernière vérification avant que le changement n'entre dans `main`, la version que toute l'équipe utilise : un deuxième regard repère les erreurs que l'auteur ne voit plus, et chacun connaît ainsi le code des autres (c'est aussi ce qu'on vous demandera à l'oral). C'est pour cela que `main` est protégée : sans l'accord d'un coéquipier, impossible de fusionner. Quand les tests sont verts (✅ en bas de la PR), cliquez sur **Merge pull request** → **Confirm merge**, puis **Delete branch**.
6. Les PR suivantes affichent *This branch has conflicts* : résolvez-les ensemble, en suivant le [guide Git, § 5](docs/guide-git.md#5-résoudre-un-conflit).
7. Quand toutes les lignes sont dans `main`, chacun revient sur `main` (nom de la branche → `main` → **Checkout**) et la met à jour (`Ctrl+T`, sur Mac `⌘ T`).

### Étape 6 — S'organiser : Scrum et le tableau de suivi (toute l'équipe, 30 min)

**Scrum** est une façon de travailler en équipe, très utilisée en entreprise. On découpe le projet en petits morceaux (ici, les blocs) et, pour chacun, on fait deux courtes réunions :
- au début, le **planning** : on lit le bloc et les spécifications, on répartit les parties, on ouvre l'issue du bloc ;
- à la fin, la **revue** (on montre ce qui marche à l'écran, chacun explique sa partie aux autres), puis la **rétrospective** (ce qui a marché, ce qui a coincé, ce qu'on change pour le bloc suivant).

À chaque bloc, chacun prendra aussi un **rôle** : Scrum Master, rédacteur, intégrateur ou testeur (voir [`SCRUM.md`](SCRUM.md)). Les rôles changeront d'un bloc à l'autre.

1. **Les rôles** : remplissez **tout** le tableau des rôles de [`SCRUM.md`](SCRUM.md), du bloc A au bloc G : pour chaque bloc, qui sera Scrum Master, rédacteur, intégrateur et testeur. Faites tourner les rôles pour que chacun les occupe tous au moins une fois. Vous pourrez ajuster le tableau en cours de route (une absence, un échange). Pour enregistrer ce changement dans `main`, procédez comme à l'étape 5 : une nouvelle branche, un commit, une PR relue par un coéquipier.
2. **Le tableau de suivi** : c'est un tableau à colonnes où chaque carte est une tâche, que l'on fait glisser de colonne en colonne au fil du travail. D'un coup d'œil, tout le monde voit qui fait quoi et ce qui bloque.
   - Sur la page du dépôt : onglet **Projects** → **New project** → modèle **Board** → nommez-le `Équipe XX` → **Create project**.
   - Les colonnes s'appellent *Todo*, *In Progress* et *Done*. Renommez-les si vous voulez (menu **…** en haut d'une colonne) et ajoutez une colonne *En relecture* (bouton **+** à droite des colonnes).
   - Ensuite, à chaque bloc, vous ajouterez l'issue au tableau (dans l'issue, colonne de droite : **Projects** → votre tableau), puis une carte par partie : **+ Add item** en bas de *Todo*, « Bloc A - partie 2 - Toto », Entrée. Vous ouvrirez la carte pour l'assigner à la bonne personne (*Assignees*).
   - Chacun déplacera ses cartes quand il commencera sa partie, quand il demandera une relecture et quand elle sera fusionnée. Le Scrum Master jettera un œil au tableau à chaque réunion.

### Étape 7 — Choisir votre univers (toute l'équipe, facultatif)

Gardez *Vice Circuit*, ou choisissez votre univers et faites-le valider par votre enseignant dans une PR ([§ 3](#3-votre-univers)).

### Étape 8 — Lancer le bloc A

Faites la réunion de planning du bloc A, puis suivez le [§ 7](#7-un-bloc-pas-à-pas).

![7. Un bloc, pas à pas](docs/images/bandeaux/07-bloc.jpg)

## 7. Un bloc, pas à pas

1. **Planning (20 min)** : lisez ensemble les 5 parties du bloc dans le backlog ([§ 8](#8-le-backlog)) et leurs spécifications dans le code (`Ctrl+Shift+F`, cherchez `Bloc X`). Répartissez les parties, puis le rédacteur ouvre une issue avec le modèle **« Planning d'un bloc »** (onglet *Issues* → **New issue**) : qui fait quelle partie, avec son `@login`.
2. **La branche du bloc** : le rédacteur crée la branche `bloc-X` depuis `main`, ajoute la lettre du bloc dans [`PROGRESSION.md`](PROGRESSION.md) (à partir de là, GitHub lance les tests de ce bloc) et la pousse.
3. **Chacun sa partie**, sur sa branche `prenom/bloc-X`, créée depuis `bloc-X` ([guide Git, § 6](docs/guide-git.md#6-à-plusieurs-sur-un-bloc)) :
   - cherchez `TODO(etudiant) — Bloc X — Partie N` (`Ctrl+Shift+F`) ; lisez la spécification **et les tests** ;
   - écrivez votre code et effacez les lignes `(void) …;` du corps provisoire ; lancez les tests du bloc (configuration `test_…` dans CLion) ;
   - bloqué ? ouvrez les [indices](docs/indices/) **un par un**, puis demandez à un coéquipier ;
   - répondez à vos 3 questions dans `reponses/bloc-X.md`.
4. **PR vers `bloc-X`** : ouvrez-la **en brouillon** (*Create draft pull request*) dès le début, avec **base : `bloc-X`** (et non `main` !). Quand votre partie est finie, cliquez sur **Ready for review** en bas de la PR : un coéquipier relit (il pose des questions, il ne corrige pas à votre place) et approuve, puis vous fusionnez. Les tests peuvent être rouges tant que les autres parties manquent.
5. **PR finale `bloc-X` → `main`**, ouverte par l'intégrateur quand toutes les parties sont dans `bloc-X` : les tests doivent être **verts**, et un coéquipier approuve.
6. **Revue et rétrospective (20 min)** : lancez le jeu, constatez ce qui remarche ; chacun explique sa partie aux autres ; notez ce qui a coincé dans `SCRUM.md`.

> [!NOTE]
> **Un bloc est terminé quand** la PR finale est fusionnée, les tests sont verts, chacun a répondu à ses questions et le jeu se lance.

![8. Le backlog](docs/images/bandeaux/08-backlog.jpg)

## 8. Le backlog

Le *backlog*, c'est la liste des fonctionnalités à réaliser. Chaque bloc a **5 parties**, de difficulté comparable, chacune décrite par sa spécification dans le code.

**Répartissez-les en équipe, en en discutant** pendant la réunion de planning. Deux règles :
- **personne ne fait deux fois de suite le même type de partie** (déplacements, collisions, hasard, règles du jeu, affichage : voir le tableau ci-dessous) ;
- **à 3 ou 4, certains font deux parties du bloc** : notez-le dans l'issue (« parties 1 et 5 : @alice-m »), et **ce n'est pas toujours la même personne** qui en fait deux. Le tableau en tête de `reponses/bloc-X.md` garde la trace de qui a fait quoi.

**A — La boîte à outils** *(semaine 1)* : des fonctions dont tous les blocs suivants ont besoin.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| borner une valeur ; tester un intervalle | passer des pixels aux cases, et inversement | distance ; rectangles qui se chevauchent | entier au hasard ; pourcentage de chances | direction vers un point ; écart entre deux angles |

**B — Le héros à pied** *(semaine 1)* : il marche dans la ville sans traverser les murs ; la caméra tourne avec lui.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| avancer, reculer, selon son regard | les cases où l'on peut marcher (`switch`) | ne pas traverser les murs, glisser le long | la caméra qui le suit et tourne en douceur | tourner ; l'animation de marche |

**C — En voiture !** *(semaine 2)* : prendre un véhicule et le conduire de façon réaliste.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| le véhicule le plus proche ; monter, descendre | accélérer, freiner, reculer, frottement | le volant | plusieurs modèles ; chocs contre le décor | chocs entre véhicules ; dégâts |

**D — Une ville vivante** *(semaine 2)* : la ville est grande, voitures et passants vivent autour du héros.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| faire apparaître des voitures au hasard autour du héros | rouler à droite ; choisir sa route aux carrefours | les feux tricolores | des passants qui flânent et s'écartent | garder ses distances ; faire disparaître ce qui est loin |

**E — Les missions** *(semaine 3)* : une cabine sonne ; récupérer une mallette, livrer une voiture au receleur…

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| tirer une mission au hasard | les étapes d'une mission (`enum`, `switch`) | chrono, récompenses, pénalités | les textes du HUD (chaînes, `snprintf`) | la cabine qui sonne ; la flèche vers l'objectif |

**F — Recherché !** *(semaine 3)* : les vols font monter les étoiles, la police poursuit le héros.

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| les étoiles, qui baissent avec le temps | faire apparaître la police | la poursuite | l'arrestation ; la fin de partie | le tableau des 5 meilleurs scores |

**G — Le pistolet à peinture** *(semaine 4)* : la touche F lance des boules de peinture qui aveuglent la police ; un garage efface les étoiles. Gardez du temps pour relire tout le code, finir vos réponses et publier la Release `v1.0` ([guide Git, § 7](docs/guide-git.md#7-tags-et-release)).

| 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|
| tirer une boule | la boule vole, puis s'écrase | toucher un passant ou une voiture | repeindre une voiture, aveugler la police | le garage de peinture |

**Le détail des 35 parties** (type, fichier et fonctions) :

| Bloc | Partie | Ce qu'on code | Type | Fichier | Fonctions |
|---|---|---|---|---|---|
| A | 1 | Bornes et intervalles | règles | `logique/outils.c` | `borner`, `bornerReel`, `estDansIntervalle` |
| A | 2 | Pixels et cases | déplacements | `logique/outils.c` | `pixelVersCase`, `caseVersPixel`, `centreDeCase` |
| A | 3 | Distances et rectangles | collisions | `logique/outils.c` | `distance`, `rectanglesSeChevauchent` |
| A | 4 | Le hasard | hasard | `logique/outils.c` | `hasardEntre`, `hasardPourcentage` |
| A | 5 | Les angles | déplacements | `logique/outils.c` | `angleVers`, `differenceAngles` |
| B | 1 | Avancer et reculer | déplacements | `logique/joueur.c` | `deplacerJoueurAPied` |
| B | 2 | Les cases où l'on peut marcher | règles | `logique/carte.c` | `typeDeCaseAuPixel`, `estPraticable` |
| B | 3 | Ne pas traverser les murs | collisions | `logique/carte.c, logique/joueur.c` | `zoneLibre`, `avancerSansTraverserLesMurs` |
| B | 4 | La caméra qui tourne | déplacements | `logique/joueur.c` | `mettreAJourCamera` |
| B | 5 | Tourner et s'animer | affichage | `logique/joueur.c` | `tournerJoueur`, `animerJoueur` |
| C | 1 | Monter et descendre | règles | `logique/vehicule.c, logique/partie.c` | `trouverVehiculeLePlusProche`, `prendreOuQuitterVehicule` |
| C | 2 | Accélérer, freiner, reculer | déplacements | `logique/vehicule.c` | `changerVitesseVehicule` |
| C | 3 | Le volant | déplacements | `logique/vehicule.c` | `tournerVehicule` |
| C | 4 | Les modèles et le décor | collisions | `logique/vehicule.c` | `caracteristiquesModele`, `positionLibreVehicule` |
| C | 5 | Les chocs entre véhicules | collisions | `logique/vehicule.c` | `resoudreCollisionVehicules` |
| D | 1 | Le trafic apparaît | hasard | `logique/trafic.c` | `apparitionVehiculeTrafic` |
| D | 2 | Voies et carrefours | règles | `logique/trafic.c` | `voieDeLaCase`, `choisirDirectionTrafic` |
| D | 3 | Les feux tricolores | règles | `logique/trafic.c` | `couleurFeu`, `doitSArreterAuFeu` |
| D | 4 | Les passants | déplacements | `logique/pieton.c` | `flanerPieton`, `fuirPieton` |
| D | 5 | Garder ses distances | collisions | `logique/trafic.c` | `obstacleDevant`, `tropLoinDuHeros` |
| E | 1 | Une mission au hasard | hasard | `logique/mission.c` | `genererMission` |
| E | 2 | La machine à états | règles | `logique/mission.c` | `mettreAJourMission` |
| E | 3 | Chrono et récompenses | règles | `logique/mission.c` | `avancerChrono`, `penaliserChoc`, `recompenseVoiture`, `secondesRestantes` |
| E | 4 | Les textes de la consigne | affichage | `logique/mission.c` | `texteConsigne` |
| E | 5 | La cabine et la flèche | hasard | `logique/mission.c` | `choisirCabine`, `objectifMission` |
| F | 1 | Les étoiles | règles | `logique/police.c` | `ajouterEtoiles`, `faireBaisserEtoiles`, `herosVuParLaPolice` |
| F | 2 | La police arrive | hasard | `logique/police.c` | `apparitionPolice` |
| F | 3 | La poursuite | déplacements | `logique/police.c` | `valeurDistance`, `descendreDistances` |
| F | 4 | L'arrestation | règles | `logique/police.c` | `verifierArrestation`, `appliquerArrestation` |
| F | 5 | Le tableau des records | affichage | `logique/scores.c` | `insererScore` |
| G | 1 | Tirer | déplacements | `logique/peinture.c` | `tirerPeinture` |
| G | 2 | La boule vole | déplacements | `logique/peinture.c` | `deplacerProjectile` |
| G | 3 | Splash ! | collisions | `logique/peinture.c` | `toucherCible` |
| G | 4 | Repeindre | règles | `logique/peinture.c` | `peindreVehicule` |
| G | 5 | Le garage de peinture | règles | `logique/police.c` | `verifierGaragePeinture` |

**Les dépendances.** Certaines parties utilisent une autre partie du même bloc (la spécification le dit). Leurs tests ne passeront qu'une fois les deux écrites : intégrez souvent la branche du bloc dans la vôtre ([guide Git, § 6](docs/guide-git.md#6-à-plusieurs-sur-un-bloc)).

### Aller plus loin

Vous avez fini avant la date finale ? Inventez un bloc « aller plus loin », avec les mêmes règles : chaque membre conçoit, écrit et teste une petite fonctionnalité dans `logique/`.
1. Décrivez-la dans une issue (la phrase « En tant que joueur, je veux… », et des critères vérifiables, avec des nombres) et faites-la **valider par votre enseignant**.
2. Écrivez la spécification au-dessus de votre fonction, dans le même format que les nôtres.
3. Écrivez **au moins 3 tests** (un cas normal, un cas limite, un cas piège) dans un nouveau fichier `tests/test_plus_loin.c` (rechargez CMake : *File → Reload CMake Project*), en vous inspirant des tests existants.

Idées : un nouveau type de mission ; des bonus d'argent cachés sur la carte ; la police qui abandonne au bout d'un temps ; des munitions de peinture à recharger au garage ; une météo qui rend la route glissante… Toucher au moteur (`moteur/`, Allegro) est possible, après accord de l'enseignant : inspirez-vous du code existant, commenté ligne par ligne.

![9. Évaluation](docs/images/bandeaux/09-evaluation.jpg)

## 9. Évaluation

**100 % de la note porte sur votre compréhension**, évaluée individuellement pendant la soutenance d'équipe. On peut vous demander :
- d'**expliquer votre code** ligne par ligne ;
- de **décoder** un morceau du code fourni ou d'un coéquipier (« que vaut `x` ici ? », « que se passe-t-il sans ce `break` ? ») ;
- de **modifier le jeu en direct**, sans IA (« la police abandonne au bout de 10 s ») ;
- d'expliquer vos **réponses écrites** (`reponses/`), un commit, une relecture ou un conflit.

Utiliser les indices n'est **pas** pénalisé : c'est votre explication qui compte.

> [!TIP]
> Le meilleur entraînement : expliquer sa partie aux autres à chaque revue.

![10. Architecture et conventions](docs/images/bandeaux/10-architecture.jpg)

## 10. Architecture et conventions

```
main.c        point d'entrée
moteur/       le graphisme avec Allegro, déjà écrit (fenêtre, clavier, dessin, caméra)
logique/      le jeu en C pur, SANS Allegro : c'est là que sont les 35 parties à écrire
tests/        un fichier de tests par thème (test_*.c) : ne les modifiez pas
assets/       images, polices, plan de la ville
docs/indices/ les indices gradués
reponses/     vos réponses aux questions de compréhension
```

**La règle d'or : `logique/` n'inclut jamais Allegro.** La logique met à jour des structures (héros, véhicules, carte…) et le moteur les dessine : c'est pour cela que la logique se teste automatiquement, sans écran.

**Conventions :** noms en français ; `camelCase` pour les fonctions et les variables, `pNom` pour les pointeurs, `PascalCase` pour les types, `MAJUSCULES` pour les `#define` ; pas de variable globale, pas d'allocation dynamique (des tableaux de taille fixe avec un champ `actif`) ; `srand` seulement dans `main.c` ; un code qui compile **sans avertissement**.

![11. FAQ](docs/images/bandeaux/11-faq.jpg)

## 11. FAQ

<details>
<summary><b>Le jeu se lance, mais rien ne bouge.</b></summary>

C'est normal tant que les blocs ne sont pas faits : chaque partie a un corps provisoire qui ne fait presque rien. Le héros marchera à la fin du bloc B.

</details>
<details>
<summary><b>Les tests de mon bloc sont rouges alors que ma partie est juste.</b></summary>

Lisez le nom du test qui échoue : s'il porte sur une autre partie du bloc (voir « Tests » dans chaque spécification), c'est qu'elle manque encore. Intégrez la branche du bloc dans la vôtre quand vos coéquipiers ont avancé.

</details>
<details>
<summary><b>Un test échoue et je ne comprends pas.</b></summary>

Ouvrez le test : il est court. Refaites-le à la main, ajoutez des `printf` provisoires dans votre fonction (à enlever ensuite), ou utilisez le débogueur de CLion (un point d'arrêt, puis 🐞).

</details>
<details>
<summary><b>Les tests de GitHub ne vérifient pas le bloc sur lequel on travaille.</b></summary>

Avez-vous ajouté sa lettre dans `PROGRESSION.md`, sur la branche du bloc ?

</details>
<details>
<summary><b>Ma PR n'apparaît pas dans la liste.</b></summary>

L'onglet *Pull requests* affiche « 1 », mais la liste est vide ? Votre PR existe : la liste s'appuie sur la recherche de GitHub, qui peut avoir quelques minutes (parfois plus) de retard sur un dépôt tout neuf. En attendant, ouvrez-la directement par son adresse, `https://github.com/ECE-Lyon/<nom-du-dépôt>/pull/1` (le numéro de la PR à la fin). Vérifiez aussi que la barre de filtre de la liste ne contient que `is:pr is:open`.

</details>
<details>
<summary><b>CMake : « La compilation d'Allegro a échoué ».</b></summary>

- **Sous Windows, avec « Windows port requires DirectInput » ou « Compilateur trop ancien »** : CLion utilise un vieux MinGW (souvent `C:\MinGW`). Dans CLion : *File → Settings → Build, Execution, Deployment → Toolchains*, choisissez le MinGW fourni avec CLion (*Toolset* : **Bundled MinGW**) et remontez-le en premier avec la flèche vers le haut. Puis supprimez `cmake-build-debug` et rechargez CMake (*File → Reload CMake Project*).
- **Sinon** : vérifiez la connexion Internet, supprimez `cmake-build-debug`, rechargez CMake. Si l'erreur revient, envoyez le message complet à votre enseignant.

</details>
<details>
<summary><b>« Merging is blocked » : impossible de fusionner la PR.</b></summary>

Une règle de protection de `main` n'est pas remplie : une approbation manque, les tests tournent encore ou échouent, ou la branche n'est pas à jour. GitHub dit laquelle sous le message ; le [guide Git, § 4](docs/guide-git.md#4-pull-requests--ouvrir-relire-fusionner) explique que faire dans chaque cas, et comment traiter les modifications demandées par un relecteur.

</details>
<details>
<summary><b>Le sujet a été corrigé : comment récupérer la correction dans notre dépôt ?</b></summary>

Votre dépôt ne reçoit pas les corrections du sujet tout seul. Suivez le [guide de mise à jour](docs/guide-mise-a-jour.md) : il explique comment récupérer les fichiers corrigés et liste toutes les mises à jour du sujet.

</details>
<details>
<summary><b>Le jeu s'arrête : « impossible de charger les polices ».</b></summary>

- **Si le dossier indiqué dans le message existe bien** (sur Mac ou sous Windows) : Allegro a été compilé sans la bibliothèque libpng, qui lit les images PNG. Les dépôts créés avant le 14 décembre 2026 ont ce problème : récupérez le `CMakeLists.txt` du sujet (il compile libpng lui-même) en suivant le [guide de mise à jour](docs/guide-mise-a-jour.md), puis rechargez CMake (*File → Reload CMake Project*) : Allegro se recompile tout seul. Relancez ensuite le jeu.
- **Si le dossier indiqué n'existe pas** (projet déplacé ou renommé après son premier chargement) : supprimez `cmake-build-debug` et rechargez CMake.
- **Si le chemin contient OneDrive, iCloud ou des caractères spéciaux** : poussez votre travail, puis clonez à nouveau le dépôt dans un dossier simple (par exemple `C:\projets\`).

</details>
<details>
<summary><b>Peut-on modifier le code fourni ?</b></summary>

Non, sauf pour « aller plus loin », avec l'accord de votre enseignant. Si vous pensez avoir trouvé un bug dans le code fourni, ouvrez une issue avec le modèle « Bug ».

</details>
<details>
<summary><b>Un membre ne travaille pas.</b></summary>

Notez-le dans `SCRUM.md` et prévenez votre enseignant **avant** la date finale.

</details>

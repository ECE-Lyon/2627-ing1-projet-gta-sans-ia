# 🌴 Vice Circuit — projet C, version sans IA

> **Prépa intégrée ECE, 1re année — Projet d'informatique en équipe (3 ou 4 étudiants)**
> Un jeu en 2D vu du dessus, inspiré des premiers *GTA*, en C avec Allegro 5.

**Durée :** 4 étapes d'environ **10 h de travail par personne** chacune (≈ 40 h au total), **à votre rythme** entre deux dates fixées par votre enseignant : un **jalon de mi-parcours** et la **date finale**.
**Livrable :** ce dépôt, avec toutes ses Pull Requests.
**Évaluation :** soutenance d'équipe, notée **à 100 % sur votre compréhension** (voir [§ 9](#9-évaluation)).
**Voie C — sans IA :** c'est ce dépôt. Les équipes des voies A et B font **le même jeu, les mêmes parties et le même oral**, avec Claude qui prépare le terrain à chaque issue. Ici, tout le terrain est déjà prêt : il ne manque que **votre code**.

---

## Sommaire

0. [Le principe : la ville est en panne](#0-le-principe--la-ville-est-en-panne)
1. [Le jeu](#1-le-jeu)
2. [Ce que vous allez apprendre](#2-ce-que-vous-allez-apprendre)
3. [Les règles : pas d'IA pour le code](#3-les-règles--pas-dia-pour-le-code)
4. [Étape 1 : mise en route](#4-étape-1--mise-en-route)
5. [Le cycle d'un bloc](#5-le-cycle-dun-bloc)
6. [Les 28 parties à écrire](#6-les-28-parties-à-écrire)
7. [Les étapes, le bloc libre et « aller plus loin »](#7-les-étapes-le-bloc-libre-et-aller-plus-loin)
8. [Architecture du code et conventions](#8-architecture-du-code-et-conventions)
9. [Évaluation](#9-évaluation)
10. [Calendrier et livrables](#10-calendrier-et-livrables)
11. [FAQ](#11-faq)

**Les guides à garder sous la main :**
- 📘 [Guide Git & GitHub](docs/guide-git.md) : branches, PR, revues, conflits, Actions.
- 💡 [Indices](docs/indices/) : 3 niveaux d'indice pour chaque partie, à ouvrir un par un.
- 🏃 [SCRUM.md](SCRUM.md) : le suivi de l'équipe. 📈 [PROGRESSION.md](PROGRESSION.md) : les blocs commencés.
- 🔤 [NOTIONS.md](NOTIONS.md) : les notions de C utilisées dans le projet.
- ⚙️ [moteur/README.md](moteur/README.md) : comment fonctionne la partie graphique.

---

## 0. Le principe : la ville est en panne

*Vice Circuit* est presque fini : la fenêtre, les menus, les images, la carte de la ville, la boucle de jeu, l'affichage, la caméra qui tourne, la poursuite par la police… tout est écrit. Mais **28 parties** du code (une cinquantaine de fonctions) ont été vidées : à leur place, il reste un corps provisoire qui ne fait rien, et une **spécification** `TODO(etudiant)`.

Lancez le jeu : la ville est **en panne**. L'écran est presque noir, rien ne bouge. Chaque bloc que vous terminez remet une partie de la ville en marche : la boîte à outils rallume la ville, le bloc B fait marcher le héros, le bloc C démarre les voitures, le bloc D anime les rues…

Pour chaque partie, vous avez :
- une **spécification** au-dessus de la fonction (ce qu'elle reçoit, ce qu'elle renvoie, des exemples, des pistes) ;
- des **tests automatiques** qui échouent tant que la partie n'est pas faite, et passent quand elle est juste ;
- **3 indices gradués** dans [`docs/indices/`](docs/indices/), à n'ouvrir qu'en cas de blocage ;
- **3 questions de compréhension** dans [`reponses/`](reponses/), auxquelles vous répondez par écrit.

---

## 1. Le jeu

Le héros, Volt, petit escroc au grand cœur, se promène dans *Vice Circuit*, une ville néon au bord de l'eau. Il « emprunte » des voitures, décroche les cabines téléphoniques qui sonnent pour obtenir des missions (récupérer une mallette, livrer une voiture au receleur) et sème la police, qu'il peut aveugler avec son pistolet à peinture.

La ville est vue du dessus et **la caméra tourne avec le héros** : il (ou sa voiture) regarde toujours vers le haut de l'écran, c'est la ville qui tourne.

| Touche | Action |
|---|---|
| ↑ / ↓ | À pied : avancer / reculer. En voiture : accélérer / freiner, puis reculer |
| ← / → | Tourner |
| E | Monter dans le véhicule le plus proche / en descendre |
| F | Pistolet à peinture |
| Espace | Pause — Échap : menu |

### Le cadre

Le ton est celui d'un **dessin animé** : personne n'est blessé. Un passant touché est éclaboussé ou voit des étoiles, une voiture de police aveuglée par la peinture zigzague. Ni arme réaliste, ni sang, ni drogue, ni alcool, ni contenu sexuel, ni moquerie visant un groupe ; aucun nom, logo ou image d'un autre jeu, film ou marque (les clins d'œil parodiques comme *Vice Circuit* sont permis).

### Votre touche

Vous pouvez personnaliser l'univers (voir [`UNIVERS.md`](UNIVERS.md)) : le nom du jeu (`logique/parametres.h`), les messages (ils sont dans le code que **vous** écrivez), et même les images du dossier [`assets/images/`](assets/images/LISEZMOI.md). Les mécaniques et les spécifications, elles, restent celles du projet.

---

## 2. Ce que vous allez apprendre

| Domaine | Contenu |
|---|---|
| **Le langage C** | Structures, pointeurs, tableaux (1D et 2D), `switch`, `enum`, chaînes, hasard, `math.h`, programmation multi-fichier. Voir [NOTIONS.md](NOTIONS.md). |
| **Lire du code** | Comprendre un projet de 4 000 lignes écrit par d'autres, retrouver où une fonction est appelée, respecter une spécification. C'est ce que font tous les jours les développeurs. |
| **Tester** | Lire des tests, comprendre pourquoi ils échouent, tester une fonction seule. |
| **Git et GitHub** | Branches, commits, Pull Requests, revues de code, conflits, GitHub Actions, tags et releases. |
| **Gestion de projet** | Scrum allégé : un sprint par bloc, tableau de suivi, rôles tournants, rétrospectives. |

---

## 3. Les règles : pas d'IA pour le code

1. **Aucune IA ne génère, complète ni corrige le code du projet** : ni ChatGPT, ni Claude, ni Copilot, ni l'assistant IA de CLion. **Désactivez la complétion par IA dans CLion** (*Settings → Plugins* : désactivez *AI Assistant* et *Full Line Code Completion* s'ils sont présents).
2. Vous pouvez utiliser une IA **comme un manuel**, pour une notion générale du cours (« qu'est-ce qu'un pointeur ? »), **sans jamais lui montrer le code du projet ni lui demander de code**. Déclarez-le dans la PR.
3. Vos sources d'aide, dans l'ordre : la spécification et les tests → les [indices](docs/indices/) niveau par niveau → un coéquipier → votre enseignant.
4. Chacun écrit **sa** partie, **depuis son propre compte GitHub**. Aider un coéquipier, c'est lui poser des questions, pas écrire à sa place.
5. Ne modifiez pas les tests, `.github/`, ni les fonctions fournies (sauf autorisation de l'enseignant pour « aller plus loin »).

> 💡 Pourquoi ? Parce que l'oral porte à 100 % sur votre compréhension. Une ligne que vous n'avez pas écrite est une ligne que vous ne saurez pas expliquer.

---

## 4. Étape 1 : mise en route

### 4.1 Le dépôt de l'équipe

1. Sur la page de ce dépôt modèle, cliquez sur **Use this template → Create a new repository**.
   - Propriétaire : `ECE-Lyon` ; nom : `2627-ing1-gta-equipe-XX` (XX = numéro de votre équipe) ; visibilité : **Private**.
2. *Settings → Collaborators and teams* : ajoutez tous les membres de l'équipe et votre enseignant.
3. Chacun clone le dépôt dans CLion (*File → New → Project from Version Control*).
   - **Au premier chargement, CMake télécharge et compile Allegro** : il faut Internet, et cela prend quelques minutes.
4. **Chacun lance le jeu** : configuration **`viceCircuit`**, puis ▶. Le menu s'affiche ; tapez `1` : la ville est en panne, c'est normal.
5. Lancez la configuration **`test_carte`** : ces tests portent sur du code fourni, ils passent déjà. Lancez ensuite **`test_outils`** : ils échouent, c'est votre premier travail.
6. Lisez `main.c`, `logique/partie.c` (surtout `mettreAJourPartie`) et [`moteur/README.md`](moteur/README.md).

### 4.2 Protéger `main`

Dans *Settings → Rules → Rulesets*, créez une règle pour `main` :
- ☑️ *Require a pull request before merging*, avec **1 approbation** ;
- ☑️ *Require status checks to pass* : ajoutez le check **`tests`** ;
- ☑️ *Block force pushes*.

### 4.3 Premier conflit (exercice obligatoire)

1. **Chaque membre** crée une branche `prenom/equipe` et ajoute **sa ligne** dans [`EQUIPE.md`](EQUIPE.md).
2. Chacun ouvre une PR, relue et approuvée par un coéquipier.
3. La première PR se merge ; **les suivantes sont en conflit**. C'est voulu : résolvez-les (voir le [guide Git, § 6](docs/guide-git.md#6-résoudre-un-conflit)).

### 4.4 L'organisation

- Créez le tableau de suivi (*Projects → New project → Board*) : colonnes *À faire*, *En cours*, *En revue*, *Terminé*.
- Remplissez la rotation des rôles dans [`SCRUM.md`](SCRUM.md), et le tableau de répartition des parties (§ 6).
- Si vous changez l'univers, remplissez [`UNIVERS.md`](UNIVERS.md) et faites-le valider par votre enseignant (PR avec l'enseignant en *reviewer*).

Ensuite : **bloc A**, puis **bloc B** (§ 5). L'étape 1 est terminée quand les blocs A et B sont dans `main`.

---

## 5. Le cycle d'un bloc

Un bloc = 4 parties = un sprint. Comptez **3 à 5 h par personne** pour sa partie, ses questions et les relectures.

```mermaid
flowchart LR
    P["Planning<br/>(issue du bloc)"] --> B["branche bloc-X<br/>+ PROGRESSION.md"]
    B --> C1["chacun : sa branche,<br/>sa partie, ses questions"]
    C1 --> R["PR vers bloc-X,<br/>relue par un coéquipier"]
    R --> F["PR bloc-X → main<br/>tests verts"]
    F --> RR["Revue + rétro<br/>(SCRUM.md)"]
```

1. **Planning (30 min).** Ouvrez une issue avec le modèle « Planning d'un bloc » : qui fait quelle partie (§ 6), date de fin visée. Lisez ensemble les spécifications du bloc.
2. **La branche du bloc.** Le Scrum Master crée la branche `bloc-X` depuis `main`, ajoute la lettre du bloc dans [`PROGRESSION.md`](PROGRESSION.md) (les tests du bloc sont alors vérifiés sur GitHub) et la pousse.
3. **Chacun sa partie**, sur sa branche `prenom/bloc-X` créée depuis `bloc-X` :
   - cherchez `TODO(etudiant) — Bloc X — Partie N` (`Ctrl+Shift+F` dans CLion) ; lisez la spécification **et les tests** ;
   - écrivez votre code ; lancez le fichier de tests du bloc (configuration `test_...` dans CLion) ;
   - bloqué ? ouvrez les [indices](docs/indices/) **un par un** ;
   - répondez à vos 3 questions dans `reponses/bloc-X.md`.
4. **PR vers `bloc-X`**, relue par un coéquipier (il pose des questions, il ne corrige pas à votre place). Ses tests peuvent être rouges tant que les autres parties manquent.
5. **PR finale `bloc-X` → `main`** quand les 4 parties sont intégrées : les tests doivent être **verts**.
6. **Revue + rétro (30 min).** Lancez le jeu, constatez ce qui remarche ; chacun explique sa partie aux autres ; notez la rétrospective dans `SCRUM.md`.

> ✅ **Un bloc est terminé quand** la PR finale est mergée, les tests sont verts, chaque membre a répondu à ses questions et le jeu se lance.

---

## 6. Les 28 parties à écrire

| Bloc | Partie | Ce qu'on code | Type | Fichier | Fonctions |
|---|---|---|---|---|---|
| A | 1 | Bornes et intervalles | calcul | `logique/outils.c` | `borner`, `bornerReel`, `estDansIntervalle` |
| A | 2 | Pixels et cases | conversion | `logique/outils.c` | `pixelVersCase`, `caseVersPixel`, `centreDeCase` |
| A | 3 | Distances et rectangles | géométrie | `logique/outils.c` | `distance`, `rectanglesSeChevauchent` |
| A | 4 | Le hasard | hasard | `logique/outils.c` | `hasardEntre`, `hasardPourcentage` |
| B | 1 | Avancer et reculer | déplacement | `logique/joueur.c` | `deplacerJoueurAPied` |
| B | 2 | Ne pas traverser les murs | collisions | `logique/carte.c` | `estPraticable`, `zoneLibre` |
| B | 3 | La caméra qui tourne | angles | `logique/joueur.c` | `mettreAJourCamera` |
| B | 4 | Tourner et s'animer | animation | `logique/joueur.c` | `tournerJoueur`, `animerJoueur` |
| C | 1 | Monter et descendre | tableaux | `logique/vehicule.c, logique/partie.c` | `trouverVehiculeLePlusProche`, `prendreOuQuitterVehicule` |
| C | 2 | Accélérer, freiner, reculer | physique | `logique/vehicule.c` | `changerVitesseVehicule` |
| C | 3 | Le volant | angles | `logique/vehicule.c` | `tournerVehicule` |
| C | 4 | La carrosserie dans le décor | collisions | `logique/vehicule.c` | `positionLibreVehicule`, `distanceAuVehicule` |
| D | 1 | Le trafic apparaît | hasard | `logique/trafic.c` | `apparitionVehiculeTrafic` |
| D | 2 | Voies et carrefours | règles | `logique/trafic.c` | `voieDeLaCase`, `choisirDirectionTrafic` |
| D | 3 | Feux et distances de sécurité | règles | `logique/trafic.c` | `couleurFeu`, `obstacleDevant` |
| D | 4 | Les passants | déplacement | `logique/pieton.c` | `flanerPieton`, `fuirPieton` |
| E | 1 | Une mission au hasard | hasard | `logique/mission.c` | `genererMission` |
| E | 2 | La machine à états | états | `logique/mission.c` | `mettreAJourMission` |
| E | 3 | Chrono et récompenses | calcul | `logique/mission.c` | `avancerChrono`, `penaliserChoc`, `recompenseVoiture`, `secondesRestantes` |
| E | 4 | Consigne et objectif | texte | `logique/mission.c` | `texteConsigne`, `objectifMission` |
| F | 1 | Les étoiles | règles | `logique/police.c` | `ajouterEtoiles`, `faireBaisserEtoiles`, `herosVuParLaPolice` |
| F | 2 | La police arrive | hasard | `logique/police.c` | `apparitionPolice` |
| F | 3 | L'arrestation | états | `logique/police.c` | `verifierArrestation`, `appliquerArrestation` |
| F | 4 | Le tableau des records | tableaux | `logique/scores.c` | `insererScore` |
| G | 1 | Tirer | tableaux | `logique/peinture.c` | `tirerPeinture` |
| G | 2 | La boule vole | déplacement | `logique/peinture.c` | `deplacerProjectile` |
| G | 3 | Splash ! | collisions | `logique/peinture.c` | `toucherCible` |
| G | 4 | Repeindre | règles | `logique/peinture.c, logique/police.c` | `peindreVehicule`, `verifierGaragePeinture` |

**Une partie par membre et par bloc.** Les parties d'un même bloc ont une difficulté comparable. **Personne ne fait deux fois de suite le même type de partie** : voici une répartition qui respecte cette règle (vous pouvez en choisir une autre, en la respectant).

| | A | B | C | D | E | F | G |
|---|---|---|---|---|---|---|---|
| Membre 1 : … | 3 | 2 | 1 | 1 | 4 | 4 | 3 |
| Membre 2 : … | 1 | 3 | 4 | 4 | 2 | 1 | 2 |
| Membre 3 : … | 2 | 4 | 2 | 3 | 1 | 3 | 1 |
| Membre 4 : … | 4 | 1 | 3 | 2 | 3 | 2 | 4 |

**En trinôme**, la partie du membre 4 est faite **à deux** (en binôme sur un même ordinateur, chacun commitant une fonction), à tour de rôle : vous devez tous savoir l'expliquer.

**Les dépendances.** Certaines parties d'un bloc utilisent une autre partie du même bloc (la spécification le dit). Leurs tests ne passeront qu'une fois les deux écrites : intégrez souvent la branche du bloc dans la vôtre (guide Git, § 7).

---

## 7. Les étapes, le bloc libre et « aller plus loin »

| Étape | Blocs | Ce qui remarche |
|---|---|---|
| 1 | A — Boîte à outils ; B — Héros à pied | La ville s'allume, le héros marche, la caméra le suit et tourne avec lui |
| 2 | C — En voiture ! ; D — Une ville vivante | On conduit ; trafic, feux et passants |
| 3 | E — Les missions ; F — Recherché ! | Cabines, missions, chrono ; étoiles, police, arrestation, meilleurs scores |
| 4 | G — Pistolet à peinture ; **H — Bloc libre** | La peinture ; votre propre fonctionnalité |

### Le bloc H : votre fonctionnalité

Au bloc H, il n'y a plus de spécification : **chaque membre conçoit, écrit et teste une petite fonctionnalité** de son choix, dans `logique/` :
1. décrivez-la dans une issue (*user story*, critères d'acceptation) et faites-la **valider par votre enseignant** ;
2. écrivez la spécification au-dessus de votre fonction, dans le même format que les nôtres ;
3. écrivez **au moins 3 tests** (un cas normal, un cas limite, un cas piège) dans un nouveau fichier `tests/test_bloc_h.c` (rechargez CMake), en vous inspirant des tests existants.

Idées : un nouveau type de mission ; des bonus d'argent cachés sur la carte ; la police qui abandonne au bout d'un temps ; des voitures qui tombent en panne d'essence ; une météo qui rend la route glissante ; une radio qui change de station (texte du HUD)…

### Aller plus loin 🚀

Vous avez fini avant la date finale ? Continuez avec d'autres blocs libres, sur le même modèle. Toucher au moteur (`moteur/`, Allegro) est possible, après accord de l'enseignant : inspirez-vous du code existant, documenté ligne par ligne.

---

## 8. Architecture du code et conventions

```
├── CMakeLists.txt     ← configuration de la compilation (fournie)
├── main.c             ← point d'entrée (fourni)
├── moteur/            ← partie graphique Allegro : fournie (voir moteur/README.md)
├── logique/           ← la logique du jeu en C pur : fournie... sauf les 28 parties TODO(etudiant)
├── tests/             ← tests automatiques (test_*.c) et mini_test.h : ne pas modifier
├── assets/            ← polices et images
├── docs/indices/      ← les indices gradués
├── reponses/          ← vos réponses aux questions de compréhension
└── .github/           ← modèles et workflows (ne pas modifier)
```

**La règle d'or : `logique/` n'inclut jamais Allegro.** La logique reçoit des structures (joueur, véhicules, carte, touches appuyées…) et les met à jour ; le moteur les affiche. C'est pour cela que la logique se teste automatiquement, sans écran.

Les conventions, à respecter dans votre code :
- noms en français : fonctions et variables en `camelCase`, pointeurs préfixés par `p` (`pPartie`), types en `PascalCase`, constantes `#define` en MAJUSCULES ; pas de « nombres magiques » ;
- **pas d'allocation dynamique** (des tableaux de taille fixe avec un champ `actif`), **pas de variable globale**, **pas de `srand`** ailleurs que dans `main.c` ;
- le code doit compiler **sans avertissement** (`-Wall -Wextra`). Les lignes `(void) parametre;` des corps provisoires sont à effacer quand vous écrivez la fonction.

---

## 9. Évaluation

**100 % de la note porte sur votre compréhension**, évaluée individuellement lors d'une soutenance d'équipe : courte démo, puis **questions individuelles**, pendant que les autres écoutent sans intervenir.

On peut vous demander :
- **d'expliquer votre code** ligne par ligne (`git blame` montre qui a écrit quoi) ;
- **de décoder** du code fourni ou un extrait inconnu (« que vaut `x` après ces lignes ? », « que se passe-t-il si on enlève ce `break` ? ») ;
- **de modifier en direct**, sans IA : « fais en sorte que la police abandonne au bout de 10 secondes » ;
- **d'expliquer la partie d'un coéquipier** : connaissez le projet entier ;
- **Git et la méthode** : un commit, un conflit, une revue ;
- **vos réponses écrites** dans `reponses/`, et les indices que vous avez utilisés.

Utiliser les indices n'est **pas** pénalisé : c'est votre explication qui compte.

---

## 10. Calendrier et livrables

| Date (fixée par l'enseignant) | Ce qui doit être dans `main` | Livrable |
|---|---|---|
| **Jalon de mi-parcours** | Étapes 1 et 2 (blocs A à D) | tag `v0.5` + démo de 5 min |
| **Date finale** | Étapes 1 à 4 (blocs A à H), plus ce que vous avez fait en « aller plus loin » | tag `v1.0` + Release |
| Ensuite | — | **Soutenance** |

Vous avancez **à votre rythme** : 20 h une semaine et 0 la suivante, c'est possible. Un repère : un bloc tous les 3 à 7 jours. Attention à deux pièges : tout faire au dernier moment, et un membre qui fait tout.

---

## 11. FAQ

**Le jeu se lance, mais l'écran est noir.**
C'est normal tant que le bloc A n'est pas fait : le moteur utilise votre boîte à outils pour savoir quelles cases dessiner.

**Les tests de mon bloc sont rouges alors que ma partie est juste.**
Lisez le message : s'il porte sur une autre partie du bloc (voir « Tests » dans chaque spécification), c'est qu'elle manque encore. Intégrez la branche du bloc dans la vôtre quand vos coéquipiers ont avancé.

**Un test échoue et je ne comprends pas pourquoi.**
Ouvrez le test (`tests/test_....c`) : il est court et commenté. Reproduisez-le à la main, avec des `printf` provisoires dans votre fonction (à enlever ensuite), ou avec le débogueur de CLion (point d'arrêt, puis 🐞).

**Les tests de GitHub ne vérifient pas le bloc sur lequel on travaille.**
Avez-vous ajouté sa lettre dans `PROGRESSION.md`, sur la branche du bloc ?

**Peut-on modifier le code fourni ?**
Non, sauf pour « aller plus loin » avec l'accord de votre enseignant. Si vous pensez avoir trouvé un bug dans le code fourni, ouvrez une issue « bug ».

**Un membre ne travaille pas.**
Le Scrum Master le note dans `SCRUM.md`. Si ça continue, prévenez votre enseignant **avant** la fin du bloc.

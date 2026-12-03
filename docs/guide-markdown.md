# 📝 Guide Markdown

> **Markdown** est un format de texte simple : on écrit du texte normal avec quelques symboles (`#`, `*`, `|`…), et GitHub le met en forme (titres, gras, listes, tableaux…).
> Les fichiers `.md` du dépôt (`README.md`, `EQUIPE.md`, `SCRUM.md`, vos réponses dans `reponses/`…), les issues, les Pull Requests et les commentaires sont tous écrits en Markdown.

**Voir le résultat :**
- **dans CLion** : ouvrez un fichier `.md`, puis cliquez sur l'icône d'aperçu (*Preview*) en haut à droite de l'éditeur ;
- **sur GitHub**, dans une issue ou un commentaire : onglet **Preview**, au-dessus de la zone de texte.

## 1. L'essentiel

| Vous écrivez | Vous obtenez |
|---|---|
| `# Titre`, `## Sous-titre`, `### Sous-sous-titre` | des titres de taille décroissante (un espace après les `#`) |
| `**gras**` | **gras** |
| `*italique*` | *italique* |
| `` `code` `` | `code` (pour un nom de fichier, de fonction, de variable) |
| `[le guide Git](docs/guide-git.md)` | [le guide Git](guide-git.md) : un lien (vers un fichier du dépôt ou une adresse web) |
| `![légende](docs/images/vice-circuit.jpg)` | une image |
| `---` seul sur sa ligne | une ligne horizontale |

**Les paragraphes** sont séparés par une **ligne vide**. Un simple retour à la ligne, sans ligne vide, ne crée pas de nouveau paragraphe.

## 2. Les listes

```
- un élément
- un autre
  - un sous-élément (2 espaces devant)

1. première étape
2. deuxième étape
```

## 3. Le code

Pour plusieurs lignes de code, encadrez-les de trois accents graves (`` ` ``, touches `Alt Gr + 7` puis Espace sous Windows, la touche à gauche de Entrée puis Espace sur Mac) et indiquez le langage : GitHub colore alors la syntaxe.

````
```c
int borner(int valeur, int min, int max) {
    return valeur;
}
```
````

## 4. Les tableaux

```
| Prénom | Login GitHub |
|---|---|
| Alice | alice-m |
| Toto | ttata |
```

- Chaque ligne du tableau est une ligne du fichier, qui commence et finit par `|` (`Alt Gr + 6` sous Windows, `⌥ + ⇧ + L` sur Mac).
- Il faut le même nombre de cases sur chaque ligne.
- La deuxième ligne (`|---|---|`) sépare les titres du contenu. On peut y aligner une colonne : `|:---|` à gauche, `|:---:|` au centre, `|---:|` à droite.
- Pas de ligne vide au milieu d'un tableau : elle le coupe en deux.
- Pour écrire une barre `|` dans une case : `\|`.

## 5. Les citations

```
> Une citation, ou une remarque mise en valeur.
```

> Une citation, ou une remarque mise en valeur.

## 6. Spécial GitHub

| Vous écrivez | Ce que fait GitHub |
|---|---|
| `- [ ] à faire` et `- [x] fait` | des **cases à cocher**, que l'on peut cocher d'un clic dans une issue ou une PR |
| `#12` | un lien vers l'issue ou la PR n° 12 |
| `Closes #12` (dans la description d'une PR) | ferme automatiquement l'issue n° 12 quand la PR est fusionnée |
| `@login` | **notifie** cette personne |
| `:tada:`, `:rocket:`, `:bug:` | des émojis : 🎉 🚀 🐛 |
| `<!-- commentaire -->` | un texte **invisible** une fois mis en forme (les modèles d'issue en contiennent : ce sont des consignes, vous pouvez les laisser ou les effacer) |
| un bloc ` ```mermaid ` | un **diagramme** dessiné à partir de texte (voir `moteur/README.md`) |

**Les encadrés** (une citation qui commence par un mot-clé) :

```
> [!NOTE]
> Une information utile.

> [!WARNING]
> Attention à ceci.
```

> [!NOTE]
> Une information utile.

> [!WARNING]
> Attention à ceci.

**Un bloc repliable**, pratique pour une longue sortie de tests dans un commentaire :

```
<details>
<summary>Sortie complète des tests</summary>

(le texte caché, qui s'affiche quand on clique)

</details>
```

## 7. Les pièges fréquents

- **Oublier la ligne vide** avant une liste, un tableau ou un bloc de code : il ne s'affiche pas correctement.
- **Oublier l'espace** après `#` ou `-` : `#Titre` n'est pas un titre.
- **Un `*` ou un `_` dans un nom** (`*pPartie`, `nb_images`) peut passer le texte en italique : mettez les noms de code entre accents graves, `` `*pPartie` ``.
- **Un lien vers un fichier** se lit depuis le fichier où il est écrit : depuis `README.md`, on écrit `docs/guide-git.md` ; depuis `docs/guide-markdown.md`, on écrit `guide-git.md`.

Pour aller plus loin : la [documentation de GitHub sur Markdown](https://docs.github.com/fr/get-started/writing-on-github/getting-started-with-writing-and-formatting-on-github/basic-writing-and-formatting-syntax).

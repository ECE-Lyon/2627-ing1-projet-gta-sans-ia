# Les images du jeu

Toutes les images de ce dossier sont **générées par un programme**, et le plan de la ville aussi ([`assets/carte/generer_carte.py`](../carte/generer_carte.py)) : [`generer_sprites.py`](generer_sprites.py) (Python, bibliothèques Pillow et NumPy). Elles sont chargées par `moteur/sprites.c`.

| Fichiers | Contenu | Taille |
|---|---|---|
| `sol-*.png` | le sol d'une case (route, trottoir, herbe, eau, parking, place, voie ferrée) et les marquages (tirets, passage piéton, bordure, ombre) | 64 × 64 px (une case) |
| `toit-0.png` à `toit-5.png` | un toit d'immeuble, pour un bloc de 4 × 4 cases | 256 × 256 px |
| `voiture-<modele>-teinte/details/ombre.png` | la carrosserie (en gris, le moteur la colore), les vitres et phares, l'ombre | environ 1,5 case de long |
| `heros-0..3.png`, `pieton-0..3-teinte.png`, `pieton-tete.png` | le héros et les passants, 4 images de marche | 40 × 40 px |
| `arbre.png`, `cabine.png`, `garage.png`, `receleur.png`, effets… | le décor et les effets | variable |
| `monument-<nom>.png` | les 18 monuments de Lyon (basilique, cathédrale, gares, musée, campus ECE…), vus du dessus | leur emprise sur la carte, en cases |

Les véhicules et les personnages sont dessinés **tournés vers la droite** (angle 0) : c'est le moteur qui les fait tourner.

## Changer l'habillage

**L'apparence du jeu fait partie de votre univers** (voir le [README, § 3](../../README.md#3-votre-univers)) : vous pouvez remplacer ces images par les vôtres, dessinées à la main (Krita, GIMP, Piskel, Aseprite…) ou générées. Deux règles :
- garder **le même nom et la même taille** (sinon, il faudrait modifier le moteur) ;
- respecter le **cadre** du README : rien qui vienne d'un autre jeu, film ou marque.

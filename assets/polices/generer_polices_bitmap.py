"""
Génère les polices « bitmap » du jeu (images PNG) à partir de la police TTF Bangers.

Pourquoi ? Le CMakeLists.txt compile Allegro sans le module TTF, qui a besoin de la bibliothèque
FreeType, absente de la plupart des ordinateurs. Le module « font » d'Allegro sait en revanche
lire une police dessinée dans une image : chaque caractère est dans une case transparente,
et les cases sont séparées par des lignes jaunes (format lu par al_grab_font_from_bitmap).

Utilisation (facultative, les PNG sont déjà fournis) : python3 generer_polices_bitmap.py
Nécessite Python 3 et Pillow (pip install pillow).
"""
from PIL import Image, ImageDraw, ImageFont

# Plages de caractères, dans le même ordre que dans moteur/jeu.c (fonction chargerPolice).
PLAGES = [(32, 126), (160, 255), (338, 339), (8211, 8212), (8217, 8217), (8230, 8230)]
TAILLES = [14, 26, 40, 72]
SEPARATEUR = (255, 255, 0, 255)   # jaune opaque
LARGEUR_IMAGE = 1024


def generer(fichier_ttf, taille, fichier_png):
    police = ImageFont.truetype(fichier_ttf, taille)
    caracteres = [chr(c) for debut, fin in PLAGES for c in range(debut, fin + 1)]
    boites = [police.getbbox(c, anchor="la") for c in caracteres]
    haut = min(0, min(b[1] for b in boites))
    ascent, descent = police.getmetrics()
    hauteur = max(ascent + descent, max(b[3] for b in boites)) - haut

    # Placement des cases, ligne par ligne, avec 1 pixel de séparateur autour de chacune.
    cases, x, y = [], 1, 1
    for c, b in zip(caracteres, boites):
        gauche = min(0, b[0])
        largeur = max(1, int(round(police.getlength(c))), b[2]) - gauche
        if x + largeur + 1 > LARGEUR_IMAGE:
            x, y = 1, y + hauteur + 1
        cases.append((c, x, y, largeur, gauche))
        x += largeur + 1

    image = Image.new("RGBA", (LARGEUR_IMAGE, y + hauteur + 1), SEPARATEUR)
    dessin = ImageDraw.Draw(image)
    for c, x, y, largeur, gauche in cases:
        dessin.rectangle([x, y, x + largeur - 1, y + hauteur - 1], fill=(0, 0, 0, 0))
        dessin.text((x - gauche, y - haut), c, font=police, fill=(255, 255, 255, 255), anchor="la")
    image.save(fichier_png)
    print(f"{fichier_png} : {len(cases)} caractères, hauteur {hauteur} px")


if __name__ == "__main__":
    for t in TAILLES:
        generer("Bangers-Regular.ttf", t, f"bangers-{t}.png")

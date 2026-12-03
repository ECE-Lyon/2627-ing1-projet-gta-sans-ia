#!/usr/bin/env python3
"""Génère les bandeaux des parties du README (docs/images/bandeaux/*.jpg).

Le fond de chaque bandeau est le même morceau de l'affiche docs/images/vice-circuit.jpg
(sous le logo), légèrement flouté, avec le titre de la partie par-dessus : police Bangers
(celle du jeu), lettres blanches cernées de sombre, halo et trait roses.

Utilisation : python3 docs/images/generer_bandeaux.py   (Pillow)
Pour changer un titre ou ajouter une partie, modifiez la liste PARTIES ; pour changer le fond, CADRAGE.
"""
import os

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ICI = os.path.dirname(os.path.abspath(__file__))
RACINE = os.path.dirname(os.path.dirname(ICI))
AFFICHE = os.path.join(ICI, "vice-circuit.jpg")
POLICE = os.path.join(RACINE, "assets", "polices", "Bangers-Regular.ttf")
SORTIE = os.path.join(ICI, "bandeaux")

LARGEUR, HAUTEUR = 1600, 260   # taille d'un bandeau, en pixels
S = 2                          # le titre est dessiné en 2x puis réduit (bords lisses)

# Le fond de tous les bandeaux : un morceau de l'affiche, sous le logo
# (x, y du coin haut gauche et largeur ; la hauteur se déduit des proportions du bandeau).
CADRAGE = (0, 640, 1672)

# (fichier, titre) : un bandeau par partie du README, dans l'ordre
PARTIES = [
    ("01-principe", "Le principe"),
    ("02-jeu", "Le jeu"),
    ("03-univers", "Votre univers"),
    ("04-apprendre", "Ce que vous allez apprendre"),
    ("05-semaines", "Les 4 semaines"),
    ("06-mise-en-route", "Semaine 1 : la mise en route"),
    ("07-bloc", "Un bloc, pas à pas"),
    ("08-backlog", "Le backlog"),
    ("09-evaluation", "Évaluation"),
    ("10-architecture", "Architecture et conventions"),
    ("11-faq", "FAQ"),
]


def fond(affiche):
    x, y, largeur = CADRAGE
    hauteur = round(largeur * HAUTEUR / LARGEUR)
    morceau = affiche.crop((x, y, x + largeur, y + hauteur))
    morceau = morceau.resize((LARGEUR, HAUTEUR), Image.LANCZOS)
    flou = 0.6 + 1.6 * (LARGEUR / largeur - 1)      # plus on agrandit, plus on floute
    morceau = morceau.filter(ImageFilter.GaussianBlur(min(flou, 3.2))).convert("RGBA")
    # une ombre douce au centre, pour que le titre se lise sur n'importe quel fond
    voile = Image.new("L", (LARGEUR, HAUTEUR), 0)
    ImageDraw.Draw(voile).ellipse((LARGEUR * 0.12, HAUTEUR * 0.08, LARGEUR * 0.88, HAUTEUR * 0.92), fill=120)
    sombre = Image.new("RGBA", (LARGEUR, HAUTEUR), (24, 6, 40, 0))
    sombre.putalpha(voile.filter(ImageFilter.GaussianBlur(60)))
    morceau.alpha_composite(sombre)
    return morceau


def titre(image, texte):
    police = ImageFont.truetype(POLICE, 96 * S)
    epaisseur = 7 * S
    morceaux = texte.split(",")                        # on écarte un peu les virgules :
    ecart = 12 * S                                      # collée au « c », la virgule ferait un « g »
    largeur_texte = sum(police.getlength(m) for m in morceaux) + (len(morceaux) - 1) * (police.getlength(",") + ecart)
    boite = list(police.getbbox(texte, stroke_width=epaisseur))
    boite[2] = boite[0] + int(largeur_texte) + 2 * epaisseur
    marge = 40 * S
    calque = Image.new("RGBA", (boite[2] - boite[0] + 2 * marge, boite[3] - boite[1] + 2 * marge), (0, 0, 0, 0))
    d = ImageDraw.Draw(calque)
    origine = (marge - boite[0], marge - boite[1])
    # le trait rose sous le titre, comme sur l'affiche
    y = calque.height - marge - 4 * S
    d.polygon([(marge * 0.6, y + 4 * S), (calque.width - marge * 0.4, y - 16 * S),
               (calque.width - marge * 0.5, y + 6 * S), (marge * 0.8, y + 12 * S)], fill=(255, 64, 170, 255))
    x_texte = origine[0]
    for k, morceau in enumerate(morceaux):
        if k > 0:
            x_texte += ecart
            d.text((x_texte, origine[1]), ",", font=police, fill=(255, 255, 255, 255), stroke_width=epaisseur, stroke_fill=(24, 6, 36, 255))
            x_texte += police.getlength(",")
        d.text((x_texte, origine[1]), morceau, font=police, fill=(255, 255, 255, 255), stroke_width=epaisseur, stroke_fill=(24, 6, 36, 255))
        x_texte += police.getlength(morceau)
    # italique : on penche le calque
    pente = 0.18
    calque = calque.transform((calque.width + int(calque.height * pente), calque.height), Image.AFFINE,
                              (1, pente, -calque.height * pente, 0, 1, 0), resample=Image.BICUBIC)
    calque = calque.resize((calque.width // S, calque.height // S), Image.LANCZOS)
    # halo néon rose
    halo = Image.new("RGBA", calque.size, (255, 70, 200, 0))
    halo.putalpha(calque.getchannel("A").filter(ImageFilter.GaussianBlur(12)).point(lambda v: min(255, v * 2)))
    largeur_max = LARGEUR * 0.86                      # les titres longs sont réduits
    if calque.width > largeur_max:
        echelle = largeur_max / calque.width
        taille = (int(calque.width * echelle), int(calque.height * echelle))
        calque, halo = calque.resize(taille, Image.LANCZOS), halo.resize(taille, Image.LANCZOS)
    x = (LARGEUR - calque.width) // 2
    y = (HAUTEUR - calque.height) // 2 - 4
    image.alpha_composite(halo, (x, y))
    image.alpha_composite(calque, (x, y))


def main():
    os.makedirs(SORTIE, exist_ok=True)
    affiche = Image.open(AFFICHE).convert("RGB")
    image_de_fond = fond(affiche)
    for nom, texte in PARTIES:
        image = image_de_fond.copy()
        titre(image, texte)
        chemin = os.path.join(SORTIE, nom + ".jpg")
        image.convert("RGB").save(chemin, quality=86, optimize=True, progressive=True)
        print(chemin)


if __name__ == "__main__":
    main()

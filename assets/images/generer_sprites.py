"""
Génère toutes les images du jeu (vue du dessus), dessinées par programme.

Utilisation (facultative, les PNG sont déjà fournis) : python3 generer_sprites.py
Nécessite Python 3, Pillow et numpy (pip install pillow numpy).

Conventions :
  - échelle : une case de la carte fait 64 pixels ;
  - véhicules et personnages sont dessinés TOURNÉS VERS LA DROITE (angle 0) ;
  - les fichiers « ...-teinte.png » sont en niveaux de gris : le jeu les colore (al_draw_tinted_...) ;
  - les fichiers « ...-details.png » se dessinent par-dessus, sans teinte.
Vous pouvez remplacer n'importe quelle image par la vôtre, en gardant le même nom et la même taille.
"""
import math
import random
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

S = 4                      # sur-échantillonnage : on dessine 4 fois plus grand puis on réduit (bords lisses)
CASE = 64


# ---------------------------------------------------------------- outils
def toile(largeur, hauteur):
    return Image.new("RGBA", (largeur * S, hauteur * S), (0, 0, 0, 0))


def reduire(image):
    return image.resize((image.width // S, image.height // S), Image.LANCZOS)


def r(*valeurs):
    """Coordonnées multipliées par l'échelle de sur-échantillonnage."""
    return [v * S for v in valeurs]


def bruit(largeur, hauteur, couleur, amplitude, graine, taille_grain=1):
    """Texture unie bruitée (asphalte, herbe...)."""
    gen = np.random.default_rng(graine)
    petit = gen.normal(0, amplitude, (hauteur // taille_grain + 1, largeur // taille_grain + 1, 1))
    grand = np.kron(petit, np.ones((taille_grain, taille_grain, 1)))[:hauteur, :largeur]
    base = np.array(couleur, dtype=float).reshape(1, 1, 3)
    rgb = np.clip(base + grand, 0, 255).astype(np.uint8)
    alpha = np.full((hauteur, largeur, 1), 255, np.uint8)
    return Image.fromarray(np.concatenate([rgb, alpha], axis=2), "RGBA")


def ombre_floue(largeur, hauteur, rayon, flou, opacite=150):
    image = Image.new("RGBA", (largeur, hauteur), (0, 0, 0, 0))
    marge = flou * 2
    ImageDraw.Draw(image).rounded_rectangle([marge, marge, largeur - marge, hauteur - marge], rayon, fill=(0, 0, 0, opacite))
    return image.filter(ImageFilter.GaussianBlur(flou))


def degrade_lateral(image, boite, centre, bord):
    """Assombrit les côtés (axe y) d'une zone pour donner du volume (carrosserie bombée)."""
    x0, y0, x1, y1 = (int(v) for v in boite)
    tableau = np.array(image).astype(float)
    for y in range(y0, y1):
        t = abs((y - (y0 + y1) / 2) / ((y1 - y0) / 2))          # 0 au centre, 1 sur les bords
        facteur = centre + (bord - centre) * t ** 2
        ligne = tableau[y, x0:x1]
        masque = ligne[:, 3] > 0
        ligne[masque, :3] *= facteur
    return Image.fromarray(np.clip(tableau, 0, 255).astype(np.uint8), "RGBA")


# ---------------------------------------------------------------- véhicules
MODELES = {
    #               longueur, largeur, début habitacle, fin habitacle (en fraction de la longueur)
    "berline":     (84, 40, 0.30, 0.72),
    "sport":       (80, 38, 0.30, 0.62),
    "camionnette": (100, 46, 0.62, 0.92),
    "police":      (86, 40, 0.30, 0.72),
}


def vehicule(nom):
    L, W, h0, h1 = MODELES[nom]
    marge = 4
    lt, ht = L + 2 * marge, W + 2 * marge
    x0, y0, x1, y1 = marge, marge, marge + L, marge + W

    # --- carrosserie (niveaux de gris, à teinter) ---
    corps = toile(lt, ht)
    d = ImageDraw.Draw(corps)
    d.rounded_rectangle(r(x0, y0, x1, y1), radius=10 * S if nom != "camionnette" else 6 * S, fill=(235, 235, 235, 255))
    if nom == "camionnette":
        d.rectangle(r(x0 + 2, y0 + 2, x0 + L * 0.58, y1 - 2), fill=(250, 250, 250, 255))                 # caisse
    else:
        d.rounded_rectangle(r(x0 + L * h0, y0 + 5, x0 + L * h1, y1 - 5), radius=6 * S, fill=(250, 250, 250, 255))   # toit
    d.ellipse(r(x0 + L * h1 - 4, y0 - 3, x0 + L * h1 + 1, y0 + 2), fill=(200, 200, 200, 255))           # rétroviseurs
    d.ellipse(r(x0 + L * h1 - 4, y1 - 2, x0 + L * h1 + 1, y1 + 3), fill=(200, 200, 200, 255))
    corps = degrade_lateral(corps, (0, y0 * S, lt * S, y1 * S), 1.0, 0.62)
    corps = reduire(corps)

    # --- détails (vitres, phares, pneus...) ---
    det = toile(lt, ht)
    d = ImageDraw.Draw(det)
    pneu = (25, 25, 28, 255)
    for px in (x0 + L * 0.16, x0 + L * 0.78):                                                       # pneus qui dépassent
        d.rounded_rectangle(r(px - 6, y0 - 1.5, px + 6, y0 + 2), 2 * S, fill=pneu)
        d.rounded_rectangle(r(px - 6, y1 - 2, px + 6, y1 + 1.5), 2 * S, fill=pneu)
    vitre = (28, 40, 62, 255)
    reflet = (120, 150, 190, 255)
    if nom == "camionnette":
        d.polygon(r(x0 + L * 0.93, y0 + 6, x0 + L * 0.98, y0 + 9, x0 + L * 0.98, y1 - 9, x0 + L * 0.93, y1 - 6), fill=vitre)
        d.line(r(x0 + L * 0.94, y0 + 10, x0 + L * 0.97, y0 + 14), fill=reflet, width=2 * S)
        for k in range(1, 6):                                                                       # nervures de la caisse
            xx = x0 + 2 + k * L * 0.58 / 6
            d.line(r(xx, y0 + 4, xx, y1 - 4), fill=(0, 0, 0, 40), width=S)
    else:
        # pare-brise (trapèze à l'avant de l'habitacle) et lunette arrière
        d.polygon(r(x0 + L * h1 - 1, y0 + 6, x0 + L * h1 + 9, y0 + 9, x0 + L * h1 + 9, y1 - 9, x0 + L * h1 - 1, y1 - 6), fill=vitre)
        d.line(r(x0 + L * h1 + 2, y0 + 10, x0 + L * h1 + 6, y0 + 15), fill=reflet, width=2 * S)
        d.polygon(r(x0 + L * h0 + 1, y0 + 7, x0 + L * h0 - 6, y0 + 9, x0 + L * h0 - 6, y1 - 9, x0 + L * h0 + 1, y1 - 7), fill=vitre)
        d.line(r(x0 + L * h0 + 4, y0 + 5, x0 + L * h1 - 3, y0 + 5), fill=vitre, width=2 * S)       # vitres latérales
        d.line(r(x0 + L * h0 + 4, y1 - 5, x0 + L * h1 - 3, y1 - 5), fill=vitre, width=2 * S)
    if nom == "sport":
        d.rectangle(r(x0 + 2, y0 + W / 2 - 4, x1 - 2, y0 + W / 2 - 2), fill=(255, 255, 255, 230))   # bandes de course
        d.rectangle(r(x0 + 2, y0 + W / 2 + 2, x1 - 2, y0 + W / 2 + 4), fill=(255, 255, 255, 230))
    if nom == "police":
        noir = (22, 22, 28, 255)
        d.rounded_rectangle(r(x1 - L * 0.24, y0 + 1, x1, y1 - 1), 8 * S, fill=noir)                 # capot noir
        d.rounded_rectangle(r(x0, y0 + 1, x0 + L * 0.2, y1 - 1), 8 * S, fill=noir)                  # coffre noir
        d.polygon(r(x0 + L * h1 - 1, y0 + 6, x0 + L * h1 + 9, y0 + 9, x0 + L * h1 + 9, y1 - 9, x0 + L * h1 - 1, y1 - 6), fill=vitre)
    d.ellipse(r(x1 - 5, y0 + 3, x1 - 1, y0 + 9), fill=(255, 250, 210, 255))                          # phares
    d.ellipse(r(x1 - 5, y1 - 9, x1 - 1, y1 - 3), fill=(255, 250, 210, 255))
    d.rectangle(r(x0 + 0.5, y0 + 4, x0 + 2.5, y0 + 10), fill=(220, 30, 40, 255))                     # feux arrière
    d.rectangle(r(x0 + 0.5, y1 - 10, x0 + 2.5, y1 - 4), fill=(220, 30, 40, 255))
    det = reduire(det)

    ombre = ombre_floue(lt + 12, ht + 12, 12, 4)
    return corps, det, ombre


def gyrophare(etat):
    L, W = MODELES["police"][:2]
    image = toile(L + 8, W + 8)
    d = ImageDraw.Draw(image)
    cx = 4 + L * 0.5
    gauche, droite = ((255, 40, 50), (40, 90, 255)) if etat == 0 else ((40, 90, 255), (255, 40, 50))
    d.rounded_rectangle(r(cx - 4, 4 + 6, cx + 4, 4 + W / 2), 2 * S, fill=gauche + (255,))
    d.rounded_rectangle(r(cx - 4, 4 + W / 2, cx + 4, 4 + W - 6), 2 * S, fill=droite + (255,))
    halo = Image.new("RGBA", image.size, (0, 0, 0, 0))
    ImageDraw.Draw(halo).ellipse(r(cx - 14, 4 + 2, cx + 14, 4 + W / 2), fill=gauche + (90,))
    ImageDraw.Draw(halo).ellipse(r(cx - 14, 4 + W / 2, cx + 14, 4 + W - 2), fill=droite + (90,))
    halo = halo.filter(ImageFilter.GaussianBlur(4 * S))
    return reduire(Image.alpha_composite(halo, image))


# ---------------------------------------------------------------- personnages (tournés vers la droite)
def personnage(image_animation, heros=False):
    taille = 40
    corps = toile(taille, taille)
    d = ImageDraw.Draw(corps)
    c = taille / 2
    pas = [5, 0, -5, 0][image_animation]                       # avance des pieds selon l'image de l'animation
    chaussure = (35, 30, 30, 255)
    d.ellipse(r(c - 3 + pas, c - 9, c + 6 + pas, c - 3), fill=chaussure)     # pied gauche
    d.ellipse(r(c - 3 - pas, c + 3, c + 6 - pas, c + 9), fill=chaussure)     # pied droit
    if heros:
        veste, tshirt, peau = (255, 70, 170, 255), (245, 245, 245, 255), (226, 182, 140, 255)
    else:
        veste, tshirt, peau = (235, 235, 235, 255), (205, 205, 205, 255), (235, 235, 235, 255)
    d.ellipse(r(c - 8 - pas * 0.4, c - 16, c + 2 - pas * 0.4, c - 8), fill=veste)   # bras (se balancent)
    d.ellipse(r(c - 8 + pas * 0.4, c + 8, c + 2 + pas * 0.4, c + 16), fill=veste)
    d.ellipse(r(c - 8, c - 13, c + 7, c + 13), fill=veste)                         # épaules
    if heros:
        d.ellipse(r(c - 1, c - 6, c + 7, c + 6), fill=tshirt)                      # t-shirt (veste ouverte)
    corps = degrade_lateral(corps, (0, (c - 16) * S, taille * S, (c + 16) * S), 1.0, 0.75)
    corps = reduire(corps)

    tete = toile(taille, taille)
    d = ImageDraw.Draw(tete)
    peau_visage = (226, 182, 140, 255)
    cheveux = (40, 28, 22, 255) if heros else (70, 52, 40, 255)
    d.ellipse(r(c - 5, c - 6.5, c + 7, c + 6.5), fill=peau_visage)           # front et nez (à l'avant, vers la droite)
    d.ellipse(r(c - 7, c - 7, c + 4, c + 7), fill=cheveux)                   # le dessus de la tête : surtout des cheveux
    d.ellipse(r(c - 4, c - 4, c + 1, c - 1), fill=tuple(min(255, v + 40) for v in cheveux[:3]) + (255,))   # reflet
    if heros:
        d.rounded_rectangle(r(c + 3.5, c - 5.5, c + 6.5, c + 5.5), 1.5 * S, fill=(15, 15, 20, 255))         # lunettes noires
    tete = reduire(tete)
    return corps, tete


# ---------------------------------------------------------------- sols
def asphalte(graine):
    return bruit(CASE, CASE, (58, 56, 66), 5, graine)


def tuiles():
    t = {}
    t["route"] = asphalte(1)
    trottoir = bruit(CASE, CASE, (128, 124, 136), 4, 2)
    d = ImageDraw.Draw(trottoir)
    for k in (0, 32):                                                       # dalles de 32 px
        d.line([(k, 0), (k, CASE)], fill=(100, 96, 108, 255), width=1)
        d.line([(0, k), (CASE, k)], fill=(100, 96, 108, 255), width=1)
    t["trottoir"] = trottoir
    t["herbe"] = bruit(CASE, CASE, (52, 112, 70), 9, 3, 2)
    eau = bruit(CASE, CASE, (28, 84, 156), 5, 4, 2)
    d = ImageDraw.Draw(eau)
    for (x, y) in ((8, 14), (34, 30), (14, 48), (44, 52)):
        d.arc([x, y, x + 16, y + 8], 200, 340, fill=(110, 170, 230, 255), width=2)
    t["eau"] = eau
    parking = asphalte(5)
    ImageDraw.Draw(parking).rectangle([0, 6, 2, CASE - 6], fill=(235, 235, 225, 255))
    t["parking"] = parking
    # marquages (transparents, posés sur la route)
    tirets = Image.new("RGBA", (CASE, 8), (0, 0, 0, 0))
    ImageDraw.Draw(tirets).rectangle([6, 2, 28, 5], fill=(240, 235, 210, 255))
    ImageDraw.Draw(tirets).rectangle([38, 2, 60, 5], fill=(240, 235, 210, 255))
    t["tirets"] = tirets
    passage = Image.new("RGBA", (CASE, CASE), (0, 0, 0, 0))
    for k in range(5):                                                       # bandes du passage piéton (axe x)
        ImageDraw.Draw(passage).rectangle([12, 4 + k * 12, 52, 10 + k * 12], fill=(235, 235, 230, 220))
    t["passage"] = passage
    bordure = Image.new("RGBA", (CASE, 6), (0, 0, 0, 0))
    ImageDraw.Draw(bordure).rectangle([0, 0, CASE, 5], fill=(170, 166, 176, 255))
    ImageDraw.Draw(bordure).line([(0, 5), (CASE, 5)], fill=(70, 68, 78, 255), width=1)
    t["bordure"] = bordure
    t["place"] = bruit(CASE, CASE, (192, 104, 72), 7, 6)                      # le sable rouge de Bellecour
    rail = bruit(CASE, CASE, (96, 88, 80), 10, 7)                            # ballast
    d = ImageDraw.Draw(rail)
    for y in range(4, CASE, 12):                                             # traverses
        d.rectangle([10, y, 54, y + 5], fill=(110, 80, 55, 255))
    for x in (18, 44):                                                       # les deux rails
        d.rectangle([x, 0, x + 2, CASE], fill=(200, 200, 205, 255))
    t["rail"] = rail
    ombre = Image.new("RGBA", (CASE, 16), (0, 0, 0, 0))
    for y in range(16):                                                      # ombre portée d'un bâtiment (dégradé)
        ImageDraw.Draw(ombre).line([(0, y), (CASE, y)], fill=(0, 0, 0, int(120 * (1 - y / 16))))
    t["ombre-bord"] = ombre
    return t


def arbre():
    """Un platane vu du dessus : une couronne ronde et touffue."""
    taille = 128
    image = toile(taille, taille)
    d = ImageDraw.Draw(image)
    rng = random.Random(7)
    ombre = Image.new("RGBA", image.size, (0, 0, 0, 0))
    ImageDraw.Draw(ombre).ellipse(r(22, 26, 112, 114), fill=(0, 0, 0, 100))
    for k in range(26):                                                      # touffes de feuillage
        a = rng.uniform(0, 2 * math.pi)
        dist = rng.uniform(0, 30)
        x, y, rayon = 64 + math.cos(a) * dist, 64 + math.sin(a) * dist, rng.uniform(12, 20)
        vert = (rng.randint(50, 80), rng.randint(110, 145), rng.randint(45, 70), 255)
        d.ellipse(r(x - rayon, y - rayon, x + rayon, y + rayon), fill=vert)
    for k in range(14):                                                      # reflets du soleil (au nord-ouest)
        x, y = 64 + rng.uniform(-30, 5), 64 + rng.uniform(-30, 5)
        d.ellipse(r(x - 5, y - 5, x + 5, y + 5), fill=(120, 175, 95, 200))
    ombre = ombre.filter(ImageFilter.GaussianBlur(4 * S))
    return reduire(Image.alpha_composite(ombre, image))


def objet_sur_trottoir(type_objet):
    image = toile(CASE, CASE)
    d = ImageDraw.Draw(image)
    if type_objet == "cabine":
        d.rounded_rectangle(r(18, 18, 50, 50), 4 * S, fill=(0, 0, 0, 90))                             # ombre
        d.rounded_rectangle(r(14, 14, 46, 46), 4 * S, fill=(0, 140, 200, 255))                       # toit de la cabine
        d.rounded_rectangle(r(18, 18, 42, 42), 3 * S, fill=(0, 170, 230, 255))
        d.rectangle(r(22, 27, 38, 33), fill=(255, 255, 255, 255))                                    # bandeau « TEL »
        for k in range(3):
            d.rectangle(r(24 + k * 5, 28.5, 26 + k * 5, 31.5), fill=(0, 120, 180, 255))
    else:
        couleur = (255, 60, 170, 255) if type_objet == "garage" else (50, 210, 130, 255)
        d.rectangle(r(4, 8, 60, 56), fill=(40, 36, 50, 255))                                          # encadrement
        d.rectangle(r(8, 12, 56, 52), fill=couleur)                                                   # rideau métallique
        for k in range(8):
            d.line(r(8, 16 + k * 5, 56, 16 + k * 5), fill=(0, 0, 0, 70), width=S)
        if type_objet == "garage":                                                                    # bombe de peinture
            d.rounded_rectangle(r(26, 22, 38, 44), 3 * S, fill=(255, 255, 255, 255))
            d.rectangle(r(29, 18, 35, 22), fill=(60, 60, 60, 255))
            d.ellipse(r(36, 16, 46, 24), fill=(255, 220, 40, 220))
        else:                                                                                         # billet
            d.rounded_rectangle(r(18, 24, 46, 40), 2 * S, fill=(220, 255, 220, 255))
            d.ellipse(r(28, 27, 36, 37), outline=(20, 120, 60, 255), width=2 * S)
    return reduire(image)


# ---------------------------------------------------------------- toits (blocs de 4 x 4 cases)
# Lyon : des toits de tuiles « canal » orangées, et quelques toits plats en zinc ou en gravier.
TOITS = [("tuiles", (178, 92, 58)), ("tuiles", (196, 118, 72)), ("zinc", (128, 134, 142)),
         ("tuiles", (164, 80, 54)), ("gravier", (150, 146, 136)), ("tuiles", (186, 104, 66))]


def toit(numero):
    taille = 4 * CASE
    genre, base = TOITS[numero]
    rng = random.Random(100 + numero)
    image = bruit(taille, taille, base, 5, 50 + numero, 2)
    d = ImageDraw.Draw(image)
    if genre == "tuiles":
        for y in range(0, taille, 8):                                        # rangées de tuiles
            d.line([(0, y), (taille, y)], fill=tuple(max(0, v - 35) for v in base) + (255,), width=2)
            for x in range((y // 8) % 2 * 6, taille, 12):
                d.line([(x, y), (x, y + 8)], fill=tuple(max(0, v - 20) for v in base) + (255,), width=1)
        d.line([(0, taille // 2), (taille, taille // 2)], fill=tuple(min(255, v + 30) for v in base) + (255,), width=5)  # faîtage
        for _ in range(rng.randint(3, 6)):                                   # cheminées
            x, y = rng.randint(20, taille - 40), rng.randint(20, taille - 40)
            d.rectangle([x + 4, y + 4, x + 22, y + 16], fill=(0, 0, 0, 70))
            d.rectangle([x, y, x + 18, y + 12], fill=(205, 196, 180, 255), outline=(120, 110, 100, 255), width=2)
    else:
        if genre == "zinc":
            for x in range(0, taille, 14):                                   # joints du zinc
                d.line([(x, 0), (x, taille)], fill=tuple(min(255, v + 25) for v in base) + (255,), width=2)
        d.rectangle([0, 0, taille - 1, taille - 1], outline=tuple(min(255, v + 40) for v in base) + (255,), width=6)
        for _ in range(rng.randint(2, 3)):                                   # climatiseurs
            x, y = rng.randint(24, taille - 70), rng.randint(24, taille - 70)
            d.rectangle([x + 4, y + 4, x + 40, y + 34], fill=(0, 0, 0, 80))
            d.rectangle([x, y, x + 36, y + 30], fill=(170, 172, 178, 255), outline=(110, 110, 118, 255), width=2)
            d.ellipse([x + 8, y + 5, x + 28, y + 25], fill=(90, 92, 100, 255))
    return image


# ---------------------------------------------------------------- monuments de Lyon (vus du dessus)
PIERRE, PIERRE_FONCEE, ARDOISE, VERRE = (232, 226, 210), (190, 182, 165), (88, 98, 112), (120, 170, 205)


def monument_vide(largeur, hauteur):
    """Une toile de largeur x hauteur CASES, et son crayon (coordonnées en pixels du jeu)."""
    image = toile(largeur * CASE, hauteur * CASE)
    return image, ImageDraw.Draw(image)


def ombre_portee(image, decalage=10):
    """Ajoute l'ombre du bâtiment (le soleil est au nord-ouest)."""
    alpha = image.split()[3].point(lambda a: 110 if a > 0 else 0)
    ombre = Image.new("RGBA", image.size, (0, 0, 0, 0))
    ombre.putalpha(alpha)
    ombre = ombre.transform(image.size, Image.AFFINE, (1, 0, -decalage * S, 0, 1, -decalage * S))
    ombre = ombre.filter(ImageFilter.GaussianBlur(3 * S))
    return reduire(Image.alpha_composite(ombre, image))


def tour_octogonale(d, x, y, rayon, couleur, toit):
    pts = []
    for k in range(8):
        a = math.pi / 8 + k * math.pi / 4
        pts += r(x + math.cos(a) * rayon, y + math.sin(a) * rayon)
    d.polygon(pts, fill=couleur, outline=(150, 140, 125, 255), width=S)
    d.ellipse(r(x - rayon * 0.55, y - rayon * 0.55, x + rayon * 0.55, y + rayon * 0.55), fill=toit)


def toit_a_deux_pans(d, x0, y0, x1, y1, couleur, horizontal=True):
    """Un toit à deux pans : un côté éclairé, un côté dans l'ombre, et le faîtage."""
    clair = tuple(min(255, v + 25) for v in couleur[:3]) + (255,)
    if horizontal:
        m = (y0 + y1) / 2
        d.rectangle(r(x0, y0, x1, m), fill=clair)
        d.rectangle(r(x0, m, x1, y1), fill=couleur)
        d.line(r(x0, m, x1, m), fill=(60, 60, 65, 255), width=2 * S)
    else:
        m = (x0 + x1) / 2
        d.rectangle(r(x0, y0, m, y1), fill=clair)
        d.rectangle(r(m, y0, x1, y1), fill=couleur)
        d.line(r(m, y0, m, y1), fill=(60, 60, 65, 255), width=2 * S)


# Le sol sous chaque monument (l'image couvre toutes ses cases) : un parvis de pierre, sauf exceptions.
SOL_MONUMENT = {"theatres": (52, 112, 70), "stade_gerland": (52, 112, 70), "serres": (52, 112, 70),
                "tour_metallique": (52, 112, 70), "statue": (192, 104, 72)}


def monument(nom, largeur, hauteur):
    image, d = monument_vide(largeur, hauteur)
    L, H = largeur * CASE, hauteur * CASE
    sol = bruit(largeur * CASE * S, hauteur * CASE * S, SOL_MONUMENT.get(nom, (176, 172, 164)), 5, 11, 2 * S)
    if nom not in SOL_MONUMENT:                    # des dalles sur le parvis
        ds = ImageDraw.Draw(sol)
        for k in range(0, largeur * CASE * S, 32 * S):
            ds.line([(k, 0), (k, hauteur * CASE * S)], fill=(150, 146, 140, 255), width=S)
        for k in range(0, hauteur * CASE * S, 32 * S):
            ds.line([(0, k), (largeur * CASE * S, k)], fill=(150, 146, 140, 255), width=S)
    if nom == "basilique":                       # Notre-Dame de Fourvière : nef blanche, 4 tours octogonales, abside
        d.rectangle(r(70, 70, L - 110, H - 70), fill=PIERRE + (255,), outline=PIERRE_FONCEE + (255,), width=2 * S)
        toit_a_deux_pans(d, 80, 90, L - 120, H - 90, ARDOISE + (255,))
        d.ellipse(r(L - 170, 95, L - 50, H - 95), fill=PIERRE + (255,), outline=PIERRE_FONCEE + (255,), width=2 * S)  # abside
        for (x, y) in ((70, 70), (L - 110, 70), (70, H - 70), (L - 110, H - 70)):
            tour_octogonale(d, x, y, 40, PIERRE + (255,), (200, 190, 170, 255))
        d.ellipse(r(18, H / 2 - 16, 50, H / 2 + 16), fill=(230, 190, 60, 255))                        # la Vierge dorée
    elif nom == "tour_metallique":                 # la « tour Eiffel » de Fourvière : treillis métallique
        c = L / 2
        for k in range(5):
            m = 14 + k * 14
            d.rectangle(r(m, m, L - m, H - m), outline=(150, 155, 165, 255), width=3 * S)
        d.line(r(14, 14, L - 14, H - 14), fill=(150, 155, 165, 255), width=2 * S)
        d.line(r(L - 14, 14, 14, H - 14), fill=(150, 155, 165, 255), width=2 * S)
        d.ellipse(r(c - 12, c - 12, c + 12, c + 12), fill=(210, 60, 60, 255))                             # balise rouge
    elif nom == "theatres":                        # les théâtres romains : gradins en demi-cercle
        for (cx, rayon) in ((L * 0.36, 170), (L * 0.80, 100)):
            for k in range(8):
                ro = rayon - k * rayon / 10
                d.pieslice(r(cx - ro, H - 30 - ro, cx + ro, H - 30 + ro), 180, 360,
                           fill=(214 - k * 6, 196 - k * 6, 160 - k * 6, 255), outline=(150, 135, 110, 255), width=S)
            d.rectangle(r(cx - rayon * 0.9, H - 34, cx + rayon * 0.9, H - 14), fill=(200, 180, 140, 255))  # la scène
    elif nom == "cathedrale":                      # Saint-Jean : longue nef, deux tours sur la façade, abside
        toit_a_deux_pans(d, 52, 70, L - 52, H - 60, ARDOISE + (255,), horizontal=False)
        d.rectangle(r(40, 60, L - 40, H - 50), outline=PIERRE_FONCEE + (255,), width=4 * S)
        for x in (40, L - 90):
            d.rectangle(r(x, 20, x + 50, 80), fill=PIERRE + (255,), outline=PIERRE_FONCEE + (255,), width=2 * S)
        d.pieslice(r(52, H - 120, L - 52, H - 10), 0, 180, fill=ARDOISE + (255,))
    elif nom == "hotel_de_ville":                  # en U autour d'une cour, beffroi au centre
        d.rectangle(r(20, 20, L - 20, H - 20), fill=ARDOISE + (255,))
        d.rectangle(r(20, 90, L - 110, H - 90), fill=(170, 160, 140, 255))                                # la cour
        d.rectangle(r(L - 80, H / 2 - 30, L - 20, H / 2 + 30), fill=PIERRE + (255,))
        d.ellipse(r(L - 68, H / 2 - 18, L - 32, H / 2 + 18), fill=(200, 180, 100, 255))                    # beffroi
    elif nom == "opera":                           # la grande verrière en demi-cylindre, noire
        d.rectangle(r(10, 10, L - 10, H - 10), fill=PIERRE + (255,))
        d.rounded_rectangle(r(26, 20, L - 26, H - 20), 60 * S, fill=(40, 42, 50, 255))
        for k in range(1, 9):
            y = 20 + k * (H - 40) / 9
            d.line(r(30, y, L - 30, y), fill=(110, 115, 130, 255), width=2 * S)
        d.line(r(L / 2, 24, L / 2, H - 24), fill=(140, 145, 160, 255), width=3 * S)
    elif nom == "statue":                          # Louis XIV à cheval, sur son piédestal
        d.rectangle(r(20, 30, L - 20, H - 30), fill=(205, 200, 190, 255), outline=(140, 135, 125, 255), width=3 * S)
        d.ellipse(r(36, 52, L - 36, H - 52), fill=(60, 80, 60, 255))
        d.ellipse(r(L / 2 - 10, 40, L / 2 + 10, 60), fill=(60, 80, 60, 255))
    elif nom == "hotel_dieu":                      # longue façade sur le Rhône, et le Grand Dôme
        toit_a_deux_pans(d, 20, 16, L - 20, H - 16, ARDOISE + (255,), horizontal=False)
        for y in (120, H - 170):
            d.rectangle(r(30, y, L - 30, y + 50), fill=(185, 175, 150, 255))                              # cours intérieures
        c = H / 2
        d.ellipse(r(L / 2 - 70, c - 70, L / 2 + 70, c + 70), fill=(120, 130, 140, 255), outline=(80, 85, 95, 255), width=3 * S)
        d.ellipse(r(L / 2 - 20, c - 20, L / 2 + 20, c + 20), fill=(200, 190, 140, 255))                    # lanternon
    elif nom in ("gare_perrache", "gare_part_dieu", "halle_tony_garnier"):
        d.rectangle(r(8, 8, L - 8, H - 8), fill=(178, 176, 170, 255), outline=(120, 118, 112, 255), width=3 * S)
        if nom == "halle_tony_garnier":            # verrières en bandes
            for x in range(60, int(L) - 40, 70):
                d.rectangle(r(x, 30, x + 30, H - 30), fill=VERRE + (255,), outline=(220, 225, 230, 255), width=S)
        else:                                      # marquises au-dessus des quais
            vertical = H > L
            n = int((L if not vertical else H) // 90)
            for k in range(1, n):
                if vertical:
                    d.rectangle(r(24, k * 90, L - 24, k * 90 + 26), fill=(205, 205, 200, 255))
                else:
                    d.rectangle(r(k * 90, 24, k * 90 + 26, H - 24), fill=(205, 205, 200, 255))
            d.rectangle(r(L / 2 - 40 if vertical else 40, 40 if vertical else H / 2 - 40,
                          L / 2 + 40 if vertical else 160, 160 if vertical else H / 2 + 40), fill=VERRE + (255,))
    elif nom == "musee_confluences":               # le « cristal » de verre et le « nuage » d'acier
        d.polygon(r(20, H - 40, 40, 120, 170, 60, 200, 190, 120, H - 30), fill=VERRE + (255,), outline=(230, 240, 250, 255))
        d.polygon(r(140, 40, L - 40, 30, L - 10, 150, L - 60, H - 30, 220, H - 60, 170, 200),
                  fill=(175, 182, 192, 255), outline=(120, 128, 140, 255))
        for k in range(6):
            d.line(r(170 + k * 30, 50, 150 + k * 40, H - 50), fill=(150, 158, 170, 255), width=S)
    elif nom == "tour_part_dieu":                  # le « Crayon » : tour aux angles arrondis, sommet en pyramide
        d.rounded_rectangle(r(12, 12, L - 12, H - 12), 40 * S, fill=(200, 140, 100, 255), outline=(150, 100, 70, 255), width=3 * S)
        c = L / 2
        for (a, b, coul) in (((24, 24), (L - 24, 24), (220, 90, 60, 255)), ((L - 24, 24), (L - 24, H - 24), (180, 60, 45, 255)),
                             ((L - 24, H - 24), (24, H - 24), (160, 50, 40, 255)), ((24, H - 24), (24, 24), (230, 110, 70, 255))):
            d.polygon(r(a[0], a[1], b[0], b[1], c, c), fill=coul)
    elif nom == "incity":                          # tour de verre bleu sous une résille blanche
        resille = toile(largeur * CASE, hauteur * CASE)
        dr = ImageDraw.Draw(resille)
        dr.rectangle(r(16, 16, L - 16, H - 16), fill=(70, 120, 170, 255))
        for k in range(-6, 7):
            dr.line(r(16 + k * 30, 16, 16 + k * 30 + (H - 32), H - 16), fill=(235, 240, 245, 255), width=2 * S)
        masque = Image.new("L", resille.size, 0)
        ImageDraw.Draw(masque).rectangle(r(16, 16, L - 16, H - 16), fill=255)    # on coupe ce qui dépasse
        image.paste(resille, (0, 0), masque)
        d.rectangle(r(16, 16, L - 16, H - 16), outline=(235, 240, 245, 255), width=4 * S)
    elif nom == "stade_gerland":                   # tribunes ovales, pelouse, piste
        d.ellipse(r(10, 10, L - 10, H - 10), fill=(150, 150, 158, 255))
        d.ellipse(r(60, 60, L - 60, H - 60), fill=(190, 90, 70, 255))                                     # la piste
        d.rectangle(r(130, 110, L - 130, H - 110), fill=(60, 150, 70, 255))                              # la pelouse
        d.rectangle(r(130, 110, L - 130, H - 110), outline=(240, 240, 240, 255), width=2 * S)
        d.line(r(L / 2, 110, L / 2, H - 110), fill=(240, 240, 240, 255), width=2 * S)
        d.ellipse(r(L / 2 - 30, H / 2 - 30, L / 2 + 30, H / 2 + 30), outline=(240, 240, 240, 255), width=2 * S)
    elif nom == "serres":                          # les grandes serres du parc de la Tête d'Or
        d.rectangle(r(10, 30, L - 10, H - 30), fill=VERRE + (230,), outline=(240, 245, 250, 255), width=3 * S)
        for x in range(30, int(L) - 10, 22):
            d.line(r(x, 30, x, H - 30), fill=(240, 245, 250, 255), width=S)
        d.ellipse(r(L / 2 - 60, 10, L / 2 + 60, H - 10), fill=(150, 200, 225, 240), outline=(240, 245, 250, 255), width=3 * S)
    elif nom == "cite_internationale":             # longue rangée de bâtiments de brique, le long du Rhône
        for k in range(10):
            x = 20 + k * (L - 40) / 10
            y = 20 + 30 * math.sin(k / 9 * math.pi)
            d.rectangle(r(x, y, x + (L - 40) / 10 - 14, y + H - 90), fill=(178, 96, 66, 255), outline=(120, 60, 40, 255), width=2 * S)
            d.rectangle(r(x + 10, y + 16, x + (L - 40) / 10 - 24, y + 40), fill=VERRE + (255,))
    elif nom == "ece":                             # le campus ECE : toit blanc, lettres E C E
        d.rectangle(r(10, 10, L - 10, H - 10), fill=(235, 238, 242, 255), outline=(30, 60, 110, 255), width=4 * S)
        bleu = (30, 60, 110, 255)
        for lettre, x0 in (("E", 50), ("C", 118), ("E", 224)):
            if lettre == "E":
                d.rectangle(r(x0, 50, x0 + 12, 142), fill=bleu)
                for y in (50, 90, 130):
                    d.rectangle(r(x0, y, x0 + 46, y + 12), fill=bleu)
            else:
                d.arc(r(x0, 50, x0 + 88, 142), 50, 310, fill=bleu, width=12 * S)
    batiment = ombre_portee(image)
    fond = reduire(sol)
    fond.alpha_composite(batiment)
    return fond


MONUMENTS = [("basilique", 9, 6), ("tour_metallique", 3, 3), ("theatres", 10, 6), ("cathedrale", 4, 6), ("hotel_de_ville", 6, 5),
             ("opera", 3, 4), ("statue", 2, 2), ("hotel_dieu", 3, 8), ("gare_perrache", 10, 4), ("musee_confluences", 7, 5),
             ("gare_part_dieu", 6, 14), ("tour_part_dieu", 3, 3), ("incity", 3, 3), ("halle_tony_garnier", 14, 5),
             ("stade_gerland", 11, 8), ("serres", 8, 3), ("cite_internationale", 26, 4), ("ece", 5, 3)]


# ---------------------------------------------------------------- effets
def effets():
    e = {}
    image = toile(16, 16)
    pts = []
    for k in range(10):
        rayon = 7.5 if k % 2 == 0 else 3.2
        a = -math.pi / 2 + k * math.pi / 5
        pts += r(8 + math.cos(a) * rayon, 8 + math.sin(a) * rayon)
    ImageDraw.Draw(image).polygon(pts, fill=(255, 225, 50, 255))
    e["etoile"] = reduire(image)
    fumee = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    ImageDraw.Draw(fumee).ellipse([4, 4, 28, 28], fill=(110, 110, 120, 150))
    e["fumee"] = fumee.filter(ImageFilter.GaussianBlur(3))
    tache = toile(28, 28)
    d = ImageDraw.Draw(tache)
    rng = random.Random(3)
    d.ellipse(r(7, 7, 21, 21), fill=(255, 0, 210, 255))
    for k in range(7):
        a = k * 0.9
        x, y = 14 + math.cos(a) * rng.uniform(7, 11), 14 + math.sin(a) * rng.uniform(7, 11)
        d.ellipse(r(x - 3, y - 3, x + 3, y + 3), fill=(255, 0, 210, 255))
    e["tache-peinture"] = reduire(tache)
    boule = toile(14, 14)
    ImageDraw.Draw(boule).ellipse(r(1, 1, 13, 13), fill=(255, 0, 210, 255))
    ImageDraw.Draw(boule).ellipse(r(3.5, 3.5, 7, 7), fill=(255, 200, 250, 255))
    e["boule-peinture"] = reduire(boule)
    e["ombre-personnage"] = ombre_floue(36, 36, 14, 3, 130)
    return e


if __name__ == "__main__":
    for nom in MODELES:
        corps, details, ombre = vehicule(nom)
        corps.save(f"voiture-{nom}-teinte.png")
        details.save(f"voiture-{nom}-details.png")
        ombre.save(f"voiture-{nom}-ombre.png")
    gyrophare(0).save("gyrophare-0.png")
    gyrophare(1).save("gyrophare-1.png")
    for i in range(4):
        corps, tete = personnage(i)
        corps.save(f"pieton-{i}-teinte.png")
        if i == 0:
            tete.save("pieton-tete.png")
        corps, tete = personnage(i, heros=True)
        Image.alpha_composite(corps, tete).save(f"heros-{i}.png")
    for nom, image in tuiles().items():
        image.save(f"sol-{nom}.png")
    arbre().save("arbre.png")
    for nom, largeur, hauteur in MONUMENTS:
        monument(nom, largeur, hauteur).save(f"monument-{nom}.png")
    for nom in ("cabine", "garage", "receleur"):
        objet_sur_trottoir(nom).save(f"{nom}.png")
    for i in range(len(TOITS)):
        toit(i).save(f"toit-{i}.png")
    for nom, image in effets().items():
        image.save(f"{nom}.png")
    print("images générées")

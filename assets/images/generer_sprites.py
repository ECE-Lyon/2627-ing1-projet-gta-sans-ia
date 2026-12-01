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
    ombre = Image.new("RGBA", (CASE, 16), (0, 0, 0, 0))
    for y in range(16):                                                      # ombre portée d'un bâtiment (dégradé)
        ImageDraw.Draw(ombre).line([(0, y), (CASE, y)], fill=(0, 0, 0, int(120 * (1 - y / 16))))
    t["ombre-bord"] = ombre
    return t


def palmier():
    taille = 128
    image = toile(taille, taille)
    d = ImageDraw.Draw(image)
    c = taille / 2
    rng = random.Random(7)
    ombre = Image.new("RGBA", image.size, (0, 0, 0, 0))
    do = ImageDraw.Draw(ombre)
    for k in range(8):
        a = k * 2 * math.pi / 8 + rng.uniform(-0.2, 0.2)
        longueur = rng.uniform(40, 52)
        for p in range(14):
            t = p / 14
            px, py = c + math.cos(a) * longueur * t, c + math.sin(a) * longueur * t
            largeur = 9 * math.sin(math.pi * min(1, t * 1.2))
            do.ellipse(r(px + 6 - largeur, py + 8 - largeur, px + 6 + largeur, py + 8 + largeur), fill=(0, 0, 0, 90))
            vert = (int(40 + 60 * t), int(130 + 70 * (1 - t)), int(60 + 20 * t), 255)
            d.ellipse(r(px - largeur, py - largeur, px + largeur, py + largeur), fill=vert)
        for p in range(2, 13):                                               # nervure centrale
            t = p / 14
            d.point(r(c + math.cos(a) * longueur * t, c + math.sin(a) * longueur * t), fill=(30, 80, 40, 255))
    d.ellipse(r(c - 7, c - 7, c + 7, c + 7), fill=(120, 84, 48, 255))       # tronc (vu de dessus)
    for k in range(3):                                                       # noix de coco
        a = k * 2.1
        d.ellipse(r(c + math.cos(a) * 5 - 3, c + math.sin(a) * 5 - 3, c + math.cos(a) * 5 + 3, c + math.sin(a) * 5 + 3), fill=(90, 60, 30, 255))
    ombre = ombre.filter(ImageFilter.GaussianBlur(3 * S))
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
TOITS = [((70, 72, 84), (255, 60, 170)), ((122, 72, 58), (0, 210, 255)), ((150, 138, 112), (255, 210, 40)),
         ((72, 86, 108), (170, 90, 255)), ((84, 100, 88), (60, 235, 150)), ((110, 106, 110), (255, 130, 40))]


def toit(numero):
    taille = 4 * CASE
    base, neon = TOITS[numero]
    rng = random.Random(100 + numero)
    image = bruit(taille, taille, base, 4, 50 + numero, 2)
    d = ImageDraw.Draw(image)
    d.rectangle([0, 0, taille - 1, taille - 1], outline=tuple(min(255, v + 45) for v in base) + (255,), width=8)   # rebord
    d.rectangle([8, 8, taille - 9, taille - 9], outline=tuple(max(0, v - 25) for v in base) + (255,), width=3)
    d.line([(3, 3), (taille - 4, 3)], fill=neon + (255,), width=3)                                                  # néon
    d.line([(3, 3), (3, taille - 4)], fill=neon + (255,), width=3)
    for _ in range(rng.randint(2, 4)):                                       # climatiseurs
        x, y = rng.randint(24, taille - 70), rng.randint(24, taille - 70)
        d.rectangle([x + 4, y + 4, x + 40, y + 34], fill=(0, 0, 0, 80))
        d.rectangle([x, y, x + 36, y + 30], fill=(170, 172, 178, 255), outline=(110, 110, 118, 255), width=2)
        d.ellipse([x + 8, y + 5, x + 28, y + 25], fill=(90, 92, 100, 255))
        d.line([(x + 18, y + 7), (x + 18, y + 23)], fill=(150, 150, 160, 255), width=2)
        d.line([(x + 10, y + 15), (x + 26, y + 15)], fill=(150, 150, 160, 255), width=2)
    if numero % 2 == 0:                                                      # verrière
        x, y = rng.randint(30, 120), rng.randint(30, 120)
        d.rectangle([x, y, x + 80, y + 50], fill=(60, 110, 150, 255), outline=(200, 210, 220, 255), width=3)
        for k in range(1, 4):
            d.line([(x + k * 20, y), (x + k * 20, y + 50)], fill=(200, 210, 220, 255), width=2)
    else:                                                                    # réservoir d'eau
        x, y = rng.randint(40, 160), rng.randint(40, 160)
        d.ellipse([x + 5, y + 5, x + 55, y + 55], fill=(0, 0, 0, 80))
        d.ellipse([x, y, x + 50, y + 50], fill=(150, 120, 90, 255), outline=(100, 80, 60, 255), width=3)
        d.ellipse([x + 15, y + 15, x + 35, y + 35], outline=(100, 80, 60, 255), width=2)
    return image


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
    palmier().save("palmier.png")
    for nom in ("cabine", "garage", "receleur"):
        objet_sur_trottoir(nom).save(f"{nom}.png")
    for i in range(len(TOITS)):
        toit(i).save(f"toit-{i}.png")
    for nom, image in effets().items():
        image.save(f"{nom}.png")
    print("images générées")

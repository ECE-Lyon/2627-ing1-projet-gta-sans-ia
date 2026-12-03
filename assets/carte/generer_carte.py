#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Dessine la carte de Lyon (240 x 220 cases, une case ≈ 30 m) pour Vice Circuit, de mémoire et de façon schématique :
la Saône et le Rhône, la Presqu'île, Fourvière et le Vieux Lyon, la Croix-Rousse, la Tête d'Or, la Part-Dieu,
la Guillotière, Gerland, Confluence... Les rues sont droites et font deux voies (c'est ce que demande le trafic).

    python3 assets/carte/generer_carte.py            # écrit logique/carte.c, logique/parametres.h, moteur/lieux.c
    python3 assets/carte/generer_carte.py --apercu   # + enseignant/carte/apercu.png

Symboles : '.' route ':' trottoir '#' bâtiment ',' herbe 'T' arbre '~' eau 'P' parking 'C' cabine
           'G' garage de peinture 'R' receleur '=' place '|' voie ferrée
"""
import os
import random
import re
import sys

H, W = 220, 240
ICI = os.path.dirname(os.path.abspath(__file__))
RACINE = os.path.abspath(os.path.join(ICI, "..", ".."))
random.seed(1857)  # l'année de la création du Parc de la Tête d'Or

# ------------------------------------------------------------------ les fleuves

def interpoler(points, ligne):
    for (l1, c1), (l2, c2) in zip(points, points[1:]):
        if l1 <= ligne <= l2:
            return c1 + (c2 - c1) * (ligne - l1) / (l2 - l1)
    return None

SAONE = [(0, 38), (12, 44), (24, 54), (34, 62), (44, 69), (56, 74), (66, 77), (80, 79), (100, 79), (116, 78),
         (132, 77), (150, 78), (168, 80), (184, 83), (198, 84), (206, 89)]
RHONE = [(0, 152), (12, 146), (24, 138), (36, 131), (48, 125), (60, 120), (72, 117), (88, 115), (104, 113),
         (120, 112), (140, 110), (160, 107), (180, 102), (196, 99), (206, 93)]
LARGEUR_SAONE, LARGEUR_RHONE = 5, 8


def eau_fleuve(points, largeur, ligne):
    c = interpoler(points, ligne)
    if c is None:
        return None
    g = int(round(c - largeur / 2))
    return g, g + largeur - 1


def est_eau(l, c):
    for pts, lg in ((SAONE, LARGEUR_SAONE), (RHONE, LARGEUR_RHONE)):
        e = eau_fleuve(pts, lg, l)
        if e and e[0] <= c <= e[1]:
            return True
    if l >= 205 and 84 <= c <= 98:            # après la confluence, le Rhône (et la Saône) partent vers le sud
        return True
    if (l - 22) ** 2 / 8.0 ** 2 + (c - 173) ** 2 / 13.0 ** 2 <= 1:   # le lac du Parc de la Tête d'Or
        return True
    return False

# ------------------------------------------------------------------ les zones (dans l'ordre de priorité)

# (nom, ligne0, ligne1, colonne0, colonne1, remplissage) — bornes incluses
# remplissage : 'parc', 'place', 'rail', 'parking', 'monument', 'pentes' (moitié parc, moitié immeubles)
ZONES = [
    ("Tête d'Or", 9, 42, 150, 197, "parc"),
    ("Fourvière", 64, 132, 33, 63, "pentes"),
    ("Sainte-Foy", 134, 200, 20, 70, "pentes"),
    ("Croix-Rousse (pentes)", 40, 58, 80, 114, "pentes"),
    ("Gerland (parc)", 196, 215, 140, 176, "parc"),
    ("Voies de Perrache", 136, 146, 86, 104, "rail"),
    ("Voies de la Part-Dieu", 30, 190, 206, 211, "rail"),
    ("Bellecour", 97, 106, 86, 103, "place"),
    ("Terreaux", 68, 72, 87, 93, "place"),
    ("Place Carnot", 130, 133, 89, 99, "parc"),
    ("Place Jean Macé", 152, 156, 140, 147, "place"),
]

# Les monuments : (identifiant d'image, nom affiché, ligne0, colonne0, hauteur, largeur) — dessinés par le moteur
MONUMENTS = [
    ("basilique", "Basilique de Fourvière", 82, 50, 6, 9),
    ("tour_metallique", "Tour métallique", 72, 45, 3, 3),
    ("theatres", "Théâtres romains", 94, 46, 6, 10),
    ("cathedrale", "Cathédrale Saint-Jean", 100, 67, 6, 4),
    ("hotel_de_ville", "Hôtel de Ville", 68, 95, 5, 6),
    ("opera", "Opéra", 68, 103, 4, 3),
    ("statue", "Statue de Louis XIV", 101, 93, 2, 2),
    ("hotel_dieu", "Grand Hôtel-Dieu", 99, 101, 8, 3),
    ("gare_perrache", "Gare de Perrache", 136, 90, 4, 10),
    ("musee_confluences", "Musée des Confluences", 194, 88, 5, 7),
    ("gare_part_dieu", "Gare Part-Dieu", 80, 198, 14, 6),
    ("tour_part_dieu", "Tour Part-Dieu « le Crayon »", 84, 182, 3, 3),
    ("incity", "Tour Incity", 92, 172, 3, 3),
    ("halle_tony_garnier", "Halle Tony Garnier", 176, 118, 5, 14),
    ("stade_gerland", "Stade de Gerland", 186, 124, 8, 11),
    ("serres", "Grandes serres", 34, 165, 3, 8),
    ("cite_internationale", "Cité internationale", 2, 156, 4, 26),
    ("ece", "Campus ECE", 112, 134, 3, 5),
]

# Les quartiers, pour le nom affiché dans le HUD : (nom, ligne0, ligne1, colonne0, colonne1). Le premier qui contient le héros gagne.
QUARTIERS = [
    ("Place Bellecour", 95, 108, 84, 105), ("Place des Terreaux", 66, 73, 85, 108),
    ("Vieux Lyon", 64, 120, 62, 76), ("Fourvière", 60, 132, 30, 62), ("Perrache", 126, 148, 82, 108),
    ("Confluence", 148, 210, 80, 104), ("Presqu'île", 60, 126, 78, 110), ("Les pentes de la Croix-Rousse", 38, 60, 70, 118),
    ("La Croix-Rousse", 2, 38, 56, 130), ("Vaise", 2, 64, 2, 52), ("Parc de la Tête d'Or", 8, 44, 146, 198),
    ("Cité internationale", 0, 8, 146, 200), ("Brotteaux", 44, 78, 120, 200), ("Part-Dieu", 78, 102, 160, 214),
    ("La Guillotière", 102, 150, 112, 160), ("Gerland", 150, 218, 100, 200), ("Saint-Just", 64, 218, 2, 30),
    ("Sainte-Foy", 132, 218, 30, 80), ("Montchat", 100, 218, 200, 238), ("Villeurbanne", 2, 100, 212, 238),
    ("Lyon 3e", 100, 150, 160, 214), ("Les berges du Rhône", 0, 219, 100, 160),
]

# ------------------------------------------------------------------ les routes

H_ROUTE = [[False] * W for _ in range(H)]   # route horizontale (deux lignes de haut)
V_ROUTE = [[False] * W for _ in range(H)]   # route verticale (deux colonnes de large)
PRIO = [[False] * W for _ in range(H)]       # grands axes, ponts, quais : jamais effacés par la réparation


def dans(l, c):
    return 0 <= l < H and 0 <= c < W


def reserve(l, c):
    """Cases où les rues des quartiers ne passent pas : monuments, places, parcs et voies ferrées."""
    for (_, l0, c0, h, w) in [(m[0], m[2], m[3], m[4], m[5]) for m in MONUMENTS]:
        if l0 - 1 <= l <= l0 + h and c0 - 1 <= c <= c0 + w:
            return True
    for (_, l0, l1, c0, c1, t) in ZONES:
        if t in ("parc", "place", "rail") and l0 <= l <= l1 and c0 <= c <= c1:
            return True
    return False


def route_h(l, c0, c1, prioritaire=False, pont=False):
    """Route horizontale sur les lignes l et l+1, de la colonne c0 à c1."""
    for c in range(max(0, c0), min(W - 1, c1) + 1):
        if not (dans(l, c) and dans(l + 1, c)):
            continue
        if (est_eau(l, c) or est_eau(l + 1, c)) and not pont:
            continue
        if not prioritaire and (reserve(l, c) or reserve(l + 1, c)):
            continue
        # pas collée à une autre route horizontale, ni à cheval sur elle (sinon : une route de 3 ou 4 voies)
        deja = H_ROUTE[l][c] and H_ROUTE[l + 1][c]
        if not deja and (H_ROUTE[l][c] or H_ROUTE[l + 1][c] or (dans(l - 1, c) and H_ROUTE[l - 1][c])
                         or (dans(l + 2, c) and H_ROUTE[l + 2][c])):
            continue
        H_ROUTE[l][c] = H_ROUTE[l + 1][c] = True
        if prioritaire:
            PRIO[l][c] = PRIO[l + 1][c] = True


def route_v(c, l0, l1, prioritaire=False, pont=False):
    for l in range(max(0, l0), min(H - 1, l1) + 1):
        if not (dans(l, c) and dans(l, c + 1)):
            continue
        if (est_eau(l, c) or est_eau(l, c + 1)) and not pont:
            continue
        if not prioritaire and (reserve(l, c) or reserve(l, c + 1)):
            continue
        deja = V_ROUTE[l][c] and V_ROUTE[l][c + 1]
        if not deja and (V_ROUTE[l][c] or V_ROUTE[l][c + 1] or (dans(l, c - 1) and V_ROUTE[l][c - 1])
                         or (dans(l, c + 2) and V_ROUTE[l][c + 2])):
            continue
        V_ROUTE[l][c] = V_ROUTE[l][c + 1] = True
        if prioritaire:
            PRIO[l][c] = PRIO[l][c + 1] = True


# 1. Le « périph » tout autour de la carte (il passe sur les fleuves)
route_h(0, 0, W - 1, True, True)
route_h(H - 2, 0, W - 1, True, True)
route_v(0, 0, H - 1, True, True)
route_v(W - 2, 0, H - 1, True, True)

# 2. Les grands axes est-ouest, avec leurs ponts (sur la Saône et le Rhône)
AXES_EO = [24, 46, 66, 86, 108, 128, 150, 176]
for l in AXES_EO:
    if l == 86:   # le cours Lafayette : pas à travers la colline de Fourvière, ni à travers la gare Part-Dieu
        route_h(l, 64, 197, True, True)
        route_h(l, 212, W - 1, True, False)
        route_h(l, 0, 30, True, False)
    elif l == 128:
        route_h(l, 70, W - 1, True, True)
        route_h(l, 0, 20, True, False)
    else:
        route_h(l, 0, W - 1, True, True)
for l in (14, 36, 58, 96, 118, 140, 164, 188):   # ponts supplémentaires sur le Rhône seulement (depuis la rive ouest)
    if 76 <= l <= 96:   # la gare Part-Dieu coupe la route
        route_h(l, eau_fleuve(RHONE, LARGEUR_RHONE, l)[0] - 8, 197, True, True)
        route_h(l, 212, W - 1, True, False)
    else:
        route_h(l, eau_fleuve(RHONE, LARGEUR_RHONE, l)[0] - 8, W - 1, True, True)

# 3. Les quais, le long des deux fleuves, entre deux ponts successifs
def quais(points, largeur, traversees, l_fin):
    """Deux routes nord-sud le long d'un fleuve, d'un pont au suivant. Un quai qui ne se décale que d'une
    ou deux colonnes d'un tronçon à l'autre est aligné (sinon le carrefour ferait 3 ou 4 cases de large)."""
    rangs = sorted(set(t for t in traversees if t < l_fin))
    troncons = []
    for a, b in zip(rangs, rangs[1:] + [l_fin]):
        e = [eau_fleuve(points, largeur, l) for l in range(a, min(b + 2, H))]
        e = [x for x in e if x]
        if e:
            troncons.append([a, b, min(x[0] for x in e) - 4, max(x[1] for x in e) + 3])
    change = True
    while change:
        change = False
        for t1, t2 in zip(troncons, troncons[1:]):
            if 0 < abs(t1[2] - t2[2]) < 3:
                t1[2] = t2[2] = min(t1[2], t2[2]); change = True
            if 0 < abs(t1[3] - t2[3]) < 3:
                t1[3] = t2[3] = max(t1[3], t2[3]); change = True
    for a, b, ouest, est in troncons:
        route_v(ouest, a, b + 1, True)
        route_v(est, a, b + 1, True)

quais(SAONE, LARGEUR_SAONE, [0] + AXES_EO, 176)
quais(RHONE, LARGEUR_RHONE, [0, 14, 24, 36, 46, 58, 66, 86, 96, 108, 118, 128, 140, 150, 164, 176, 188], 188)

# 4. Les grands axes nord-sud de chaque rive
route_v(95, 66, 96, True)     # rue de la République (Terreaux -> Bellecour)
route_v(94, 107, 128, True)   # rue Victor-Hugo (Bellecour -> Perrache)
route_v(150, 44, 216, True)   # rue Garibaldi
route_v(172, 44, 196, True)   # boulevard des Belges / Vivier-Merle
route_v(196, 44, 216, True)
route_v(90, 2, 40, True)      # le plateau de la Croix-Rousse
route_v(110, 2, 40, True)

# 5. Les rues des quartiers : (ligne0, ligne1, colonne0, colonne1, pas en lignes, pas en colonnes)
QUARTIERS_RUES = [
    (2, 64, 2, 36, 12, 12),        # Vaise (et le coin des tests : routes en 12-13, 24-25...)
    (2, 40, 60, 130, 8, 10),       # Croix-Rousse
    (40, 64, 76, 116, 6, 8),       # les pentes
    (66, 128, 82, 108, 6, 7),      # Presqu'île
    (128, 200, 80, 106, 8, 8),     # Perrache, Confluence
    (64, 120, 60, 76, 6, 6),       # Vieux Lyon
    (66, 218, 2, 34, 9, 10),       # Saint-Just, Point du Jour
    (130, 216, 20, 76, 12, 12),    # Sainte-Foy (clairsemé)
    (44, 100, 118, 206, 7, 7),     # Brotteaux, Part-Dieu
    (100, 160, 112, 206, 7, 7),    # Guillotière, 3e
    (160, 216, 100, 206, 10, 10),  # Gerland
    (2, 216, 212, 238, 8, 8),      # Villeurbanne, Montchat
    (2, 44, 196, 212, 8, 8),
]
for (l0, l1, c0, c1, pl, pc) in QUARTIERS_RUES:
    for l in range(l0, l1 + 1, pl):
        route_h(l, c0, c1)
    for c in range(c0, c1 + 1, pc):
        route_v(c, l0, l1)

# 6. Quelques montées dans les collines
route_v(56, 46, 132, True)    # la montée vers Fourvière et Saint-Just
route_v(30, 66, 218, True)

# ------------------------------------------------------------------ nettoyage du réseau

def route(l, c):
    return dans(l, c) and (H_ROUTE[l][c] or V_ROUTE[l][c])


def longueur(l, c, dl, dc):
    n = 1
    k = 1
    while route(l + k * dl, c + k * dc):
        n += 1
        k += 1
    k = 1
    while route(l - k * dl, c - k * dc):
        n += 1
        k += 1
    return n


def effacer(l, c):
    H_ROUTE[l][c] = V_ROUTE[l][c] = False


def nettoyer():
    """Retire ce que le trafic ne sait pas gérer : routes d'une seule voie, culs-de-sac, gros carrefours."""
    change = True
    while change:
        change = False
        for l in range(H):
            for c in range(W):
                if not route(l, c):
                    continue
                lv, lh = longueur(l, c, 1, 0), longueur(l, c, 0, 1)
                if lv <= 2 and lh <= 2:                       # un petit bout de route isolé
                    effacer(l, c); change = True; continue
                if lv == 1 or lh == 1:                         # une seule voie de large
                    effacer(l, c); change = True; continue
                # Cul-de-sac : bout d'une route verticale (2 de large) sans rien au-dessus (ou au-dessous)
                if lh == 2:
                    for dl in (-1, 1):
                        if not route(l + dl, c) and lv >= 3:
                            # c'est la fin d'une route verticale : y a-t-il une route perpendiculaire ici ?
                            if longueur(l, c, 0, 1) == 2:
                                effacer(l, c); change = True
                            break
                if route(l, c) and lv == 2:
                    for dc in (-1, 1):
                        if not route(l, c + dc) and lh >= 3:
                            if longueur(l, c, 1, 0) == 2:
                                effacer(l, c); change = True
                            break


nettoyer()


def erreurs_reseau():
    """Vérifie que chaque case de route est une voie (2 de large) ou un carrefour de 2 x 2 cases."""
    erreurs = []
    vu = set()
    for l in range(H):
        for c in range(W):
            if not route(l, c):
                continue
            lv, lh = longueur(l, c, 1, 0), longueur(l, c, 0, 1)
            if lv >= 3 and lh >= 3:
                if (l, c) in vu:
                    continue
                # la composante du carrefour
                pile, comp = [(l, c)], set([(l, c)])
                while pile:
                    a, b = pile.pop()
                    for da, db in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                        x, y = a + da, b + db
                        if (x, y) not in comp and route(x, y) and longueur(x, y, 1, 0) >= 3 and longueur(x, y, 0, 1) >= 3:
                            comp.add((x, y)); pile.append((x, y))
                vu |= comp
                ls = [p[0] for p in comp]; cs = [p[1] for p in comp]
                if len(comp) != 4 or max(ls) - min(ls) != 1 or max(cs) - min(cs) != 1:
                    erreurs.append(("carrefour", min(ls), min(cs), len(comp)))
            elif not ((lv == 2 and lh >= 3) or (lh == 2 and lv >= 3)):
                erreurs.append(("voie", l, c, lv, lh))
    return erreurs


def reparer(max_tours=30):
    """Supprime les routes de quartier qui créent de gros carrefours, puis renettoie."""
    print("erreurs avant réparation :", len(erreurs_reseau()))
    for _ in range(max_tours):
        err = [e for e in erreurs_reseau()]
        if not err:
            return []
        for e in err:
            if e[0] == "carrefour":
                l, c = e[1], e[2]
                # on efface le morceau de route le plus court qui touche ce carrefour
                for (a, b) in [(l + i, c + j) for i in range(-2, 6) for j in range(-2, 6)]:
                    if dans(a, b) and route(a, b) and not PRIO[a][b]:
                        effacer(a, b)
            elif not PRIO[e[1]][e[2]]:
                effacer(e[1], e[2])
            else:
                print("erreur sur un grand axe :", e)
        nettoyer()
    return erreurs_reseau()

# ------------------------------------------------------------------ les monuments dans les îlots

def placer_monuments():
    """Décale chaque monument (de quelques cases au plus) pour qu'il tienne dans un îlot : ni route, ni trottoir,
    ni eau sous lui, et pas collé à un autre monument."""
    places = []
    for i, (ident, nom, l0, c0, h, w) in enumerate(MONUMENTS):
        def libre(l, c):
            for a in range(l - 1, l + h + 1):
                for b in range(c - 1, c + w + 1):
                    dedans = l <= a < l + h and c <= b < c + w
                    if not dans(a, b) or route(a, b) or (dedans and est_eau(a, b)):
                        return False
            for (pl, pc, ph, pw) in places:
                if l < pl + ph + 1 and pl < l + h + 1 and c < pc + pw + 1 and pc < c + w + 1:
                    return False
            return True
        trouve = None
        for rayon in range(0, 9):
            for dl in range(-rayon, rayon + 1):
                for dc in range(-rayon, rayon + 1):
                    if max(abs(dl), abs(dc)) == rayon and trouve is None and libre(l0 + dl, c0 + dc):
                        trouve = (l0 + dl, c0 + dc)
        if trouve is None:
            print("ATTENTION : pas de place pour le monument", nom)
            trouve = (l0, c0)
        elif trouve != (l0, c0):
            print("monument déplacé : %s de %s à %s" % (nom, (l0, c0), trouve))
        MONUMENTS[i] = (ident, nom, trouve[0], trouve[1], h, w)
        places.append((trouve[0], trouve[1], h, w))


# ------------------------------------------------------------------ assemblage de la grille

def construire():
    g = [["#"] * W for _ in range(H)]
    for l in range(H):
        for c in range(W):
            if est_eau(l, c):
                g[l][c] = "~"
    # zones de remplissage (avant les routes et les trottoirs)
    for (_, l0, l1, c0, c1, t) in ZONES:
        for l in range(l0, l1 + 1):
            for c in range(c0, c1 + 1):
                if g[l][c] == "~":
                    continue
                if t == "parc":
                    g[l][c] = ","
                elif t == "place":
                    g[l][c] = "="
                elif t == "rail":
                    g[l][c] = "|"
                elif t == "pentes":
                    g[l][c] = "," if (l // 5 + c // 6) % 3 != 0 else "#"
    for l in range(H):
        for c in range(W):
            if route(l, c):
                g[l][c] = "."
    # trottoirs : autour des routes, et le long des fleuves (les berges)
    for l in range(H):
        for c in range(W):
            if g[l][c] in "#,|":
                pres_route = any(route(l + a, c + b) for a in (-1, 0, 1) for b in (-1, 0, 1))
                pres_eau = any(dans(l + a, c + b) and est_eau(l + a, c + b) for a in (-1, 0, 1) for b in (-1, 0, 1))
                if pres_route and g[l][c] != "|":
                    g[l][c] = ":"
                elif pres_eau and g[l][c] == "#":
                    g[l][c] = ","     # les berges : de l'herbe
    # les monuments posés sur des bâtiments
    for (_, _, l0, c0, h, w) in MONUMENTS:
        for l in range(l0, l0 + h):
            for c in range(c0, c0 + w):
                if g[l][c] not in ".~":
                    g[l][c] = "#"
    # arbres dans les parcs et les pentes
    for l in range(1, H - 1):
        for c in range(1, W - 1):
            if g[l][c] == "," and random.random() < 0.16:
                if all(g[l + a][c + b] != "T" for a in (-1, 0, 1) for b in (-1, 0, 1)):
                    g[l][c] = "T"
    # quelques parkings dans les cœurs d'îlots
    for l in range(2, H - 2):
        for c in range(2, W - 2):
            if g[l][c] == "#" and random.random() < 0.004:
                for a in range(3):
                    for b in range(3):
                        if g[l + a][c + b] == "#" and not dans_monument(l + a, c + b):
                            g[l + a][c + b] = "P"
    return g


def dans_monument(l, c):
    return any(l0 <= l < l0 + h and c0 <= c < c0 + w for (_, _, l0, c0, h, w) in MONUMENTS)


def trottoir_proche(g, l, c):
    """La case de trottoir la plus proche de (l, c)."""
    for r in range(0, 30):
        for a in range(-r, r + 1):
            for b in range(-r, r + 1):
                if max(abs(a), abs(b)) == r and dans(l + a, c + b) and g[l + a][c + b] == ":":
                    return l + a, c + b
    raise ValueError("pas de trottoir près de %d, %d" % (l, c))


CABINES = [(69, 88), (95, 98), (110, 90), (120, 70), (60, 100), (30, 90), (20, 20), (50, 140), (90, 160),
           (104, 140), (130, 180), (160, 130), (200, 110), (175, 90), (140, 40), (80, 15), (60, 220), (150, 225),
           (30, 205), (190, 200)]
GARAGES = [(45, 30), (115, 150), (180, 160), (75, 222)]
RECELEURS = [(140, 120), (30, 120), (205, 225)]
DEPART = (110, 134)   # devant le campus ECE (rue Bonnefoi, Lyon 3e)


def placer_speciaux(g):
    for liste, symbole in ((CABINES, "C"), (GARAGES, "G"), (RECELEURS, "R")):
        for (l, c) in liste:
            a, b = trottoir_proche(g, l, c)
            g[a][b] = symbole
    return trottoir_proche(g, *DEPART)

# ------------------------------------------------------------------ sorties


def ecrire_c(g, depart):
    chemin = os.path.join(RACINE, "logique", "carte.c")
    texte = open(chemin, encoding="utf-8").read()
    lignes = "".join('        "%s",\n' % "".join(ligne) for ligne in g)
    texte = re.sub(r"(        /\* DEBUT DU PLAN[^\n]*\n).*?(        /\* FIN DU PLAN \*/)", lambda m: m.group(1) + lignes + m.group(2),
                   texte, flags=re.S)
    open(chemin, "w", encoding="utf-8").write(texte)
    chemin = os.path.join(RACINE, "logique", "parametres.h")
    texte = open(chemin, encoding="utf-8").read()
    texte = re.sub(r"(#define LIGNE_DEPART +)\d+", lambda m: m.group(1) + str(depart[0]), texte)
    texte = re.sub(r"(#define COLONNE_DEPART +)\d+", lambda m: m.group(1) + str(depart[1]), texte)
    open(chemin, "w", encoding="utf-8").write(texte)


def ecrire_lieux():
    """moteur/lieux.c : les monuments et les quartiers, pour l'affichage."""
    def chaine(s):
        return '"' + s.replace('"', '\\"') + '"'
    m = ",\n".join("        { %s, %s, %d, %d, %d, %d }" % (chaine(i), chaine(n), l0, c0, h, w) for (i, n, l0, c0, h, w) in MONUMENTS)
    q = ",\n".join("        { %s, %d, %d, %d, %d }" % (chaine(n), l0, l1, c0, c1) for (n, l0, l1, c0, c1) in QUARTIERS)
    texte = '''/*
 * lieux.c — Les monuments et les quartiers de Lyon (écrit par assets/carte/generer_carte.py : ne pas modifier à la main).
 */
#include <stddef.h>
#include "lieux.h"

const Monument *monument(int numero) {
    static const Monument monuments[NB_MONUMENTS] = {
%s
    };
    return (numero >= 0 && numero < NB_MONUMENTS) ? &monuments[numero] : NULL;
}

const char *nomDuQuartier(int ligne, int colonne) {
    static const Quartier quartiers[] = {
%s
    };
    int i;

    for (i = 0; i < (int) (sizeof quartiers / sizeof quartiers[0]); i++) {
        if (ligne >= quartiers[i].ligne0 && ligne <= quartiers[i].ligne1
            && colonne >= quartiers[i].colonne0 && colonne <= quartiers[i].colonne1) {
            return quartiers[i].nom;
        }
    }
    return "Lyon";
}
''' % (m, q)
    open(os.path.join(RACINE, "moteur", "lieux.c"), "w", encoding="utf-8").write(texte)
    h = open(os.path.join(RACINE, "moteur", "lieux.h"), encoding="utf-8").read() if os.path.exists(os.path.join(RACINE, "moteur", "lieux.h")) else None
    entete = '''/*
 * lieux.h — Les monuments et les quartiers de Lyon, pour l'affichage (moteur).
 */
#ifndef LIEUX_H
#define LIEUX_H

#define NB_MONUMENTS %d

typedef struct {
    const char *image;    /* nom de l'image : assets/images/monument-<image>.png */
    const char *nom;      /* nom affiché quand le héros passe à côté */
    int ligne, colonne;   /* case du coin haut-gauche */
    int hauteur, largeur; /* en cases */
} Monument;

typedef struct {
    const char *nom;
    int ligne0, ligne1, colonne0, colonne1;   /* rectangle de cases (bornes comprises) */
} Quartier;

/* Le monument numéro `numero` (de 0 à NB_MONUMENTS - 1), ou NULL. */
const Monument *monument(int numero);

/* Le nom du quartier qui contient la case (ligne, colonne). */
const char *nomDuQuartier(int ligne, int colonne);

#endif
''' % len(MONUMENTS)
    open(os.path.join(RACINE, "moteur", "lieux.h"), "w", encoding="utf-8").write(entete)


def apercu(g, chemin):
    from PIL import Image
    couleurs = {".": (90, 90, 100), ":": (175, 172, 165), "#": (150, 95, 75), ",": (110, 170, 90), "T": (40, 110, 50),
                "~": (60, 120, 190), "P": (120, 120, 130), "C": (0, 220, 255), "G": (255, 60, 170), "R": (60, 220, 140),
                "=": (220, 140, 90), "|": (70, 60, 60)}
    k = 4
    img = Image.new("RGB", (W * k, H * k))
    px = img.load()
    for l in range(H):
        for c in range(W):
            coul = couleurs[g[l][c]]
            if dans_monument(l, c):
                coul = (250, 240, 200)
            for a in range(k):
                for b in range(k):
                    px[c * k + b, l * k + a] = coul
    img.save(chemin)


if __name__ == "__main__":
    restantes = reparer()
    for e in restantes[:20]:
        print("ERREUR réseau :", e)
    placer_monuments()
    grille = construire()
    depart = placer_speciaux(grille)
    nb_route = sum(ligne.count(".") for ligne in grille)
    print("routes : %d cases, %d erreurs, départ en %s" % (nb_route, len(restantes), depart))
    if "--apercu" in sys.argv:
        apercu(grille, os.path.join(ICI, "apercu.png"))
    if not restantes:
        ecrire_c(grille, depart)
        ecrire_lieux()

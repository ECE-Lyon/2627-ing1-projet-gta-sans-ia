#!/usr/bin/env python3
"""Génère docs/sujet.pdf : le README (le sujet), puis toutes les autres pages en annexe.

Les liens fonctionnent dans le PDF :
- un lien vers une page ou une section du dépôt mène à la page ou à la section dans le PDF ;
- un lien vers un autre fichier (code, image, dossier) mène à ce fichier sur GitHub ;
- les liens web restent des liens web.

Outils : pandoc (Markdown -> HTML) et Google Chrome sans fenêtre (HTML -> PDF).
Utilisation : python3 docs/generer_pdf.py
Ce programme est lancé automatiquement par .github/workflows/pdf.yml quand un .md change.
"""
import datetime
import html
import os
import re
import shutil
import subprocess
import sys
import tempfile
import urllib.parse

ICI = os.path.dirname(os.path.abspath(__file__))
RACINE = os.path.dirname(ICI)
SORTIE = os.path.join(ICI, "sujet.pdf")
DEPOT_GITHUB = "https://github.com/ECE-Lyon/2627-ing1-projet-gta-sans-ia"

# (fichier, intitulé dans le sommaire) : le sujet, puis les annexes dans l'ordre
DOCUMENTS = [
    ("README.md", "Le sujet"),
    ("docs/guide-git.md", "Guide Git et GitHub"),
    ("docs/guide-markdown.md", "Guide Markdown"),
    ("docs/guide-mise-a-jour.md", "Mettre à jour votre dépôt"),
    ("SCRUM.md", "Journal de l'équipe (SCRUM.md)"),
    ("EQUIPE.md", "L'équipe (EQUIPE.md)"),
    ("PROGRESSION.md", "La progression (PROGRESSION.md)"),
    ("NOTIONS.md", "Les notions de C (NOTIONS.md)"),
    ("reponses/README.md", "Les réponses aux questions (reponses/)"),
    ("moteur/README.md", "Le moteur graphique (moteur/)"),
    ("assets/images/LISEZMOI.md", "Les images du jeu (assets/images/)"),
]

ALERTES = {"NOTE": "Note", "TIP": "Conseil", "IMPORTANT": "Important", "WARNING": "Attention", "CAUTION": "Danger"}

CSS = """
@page { size: A4; margin: 16mm 15mm 18mm 15mm;
        @bottom-center { content: counter(page) " / " counter(pages); font: 8.5pt "DejaVu Sans", sans-serif; color: #8a7a96; } }
@page :first { @bottom-center { content: none; } }
html { -webkit-print-color-adjust: exact; print-color-adjust: exact; }
body { font-family: "DejaVu Sans", "Liberation Sans", Arial, sans-serif, "Noto Color Emoji";
       font-size: 9.6pt; line-height: 1.45; color: #221a2b; }
a { color: #b0287a; text-decoration: none; }
h1, h2, h3, h4 { color: #3b1660; line-height: 1.25; break-after: avoid; }
h1 { font-size: 20pt; margin: 0 0 8pt; }
h2 { font-size: 14.5pt; margin: 14pt 0 6pt; border-bottom: 2px solid #f0c3e0; padding-bottom: 2pt; }
h3 { font-size: 11.5pt; margin: 12pt 0 4pt; }
p, li { orphans: 3; widows: 3; }
img { max-width: 100%; }
p:has(> img) { margin: 10pt 0 4pt; break-after: avoid; }
code { font-family: "DejaVu Sans Mono", monospace; font-size: 8.6pt; background: #f4eef8; padding: 0 2px; border-radius: 3px; }
pre { background: #f4eef8; border-left: 3px solid #c58ad9; padding: 6pt 8pt; white-space: pre-wrap; break-inside: avoid; }
pre code { background: none; padding: 0; }
table { border-collapse: collapse; width: 100%; margin: 6pt 0; break-inside: avoid; font-size: 9pt; }
th, td { border: 1px solid #ddd0e6; padding: 3pt 5pt; vertical-align: top; text-align: left; }
th { background: #f4eef8; }
blockquote { margin: 6pt 0; padding: 4pt 10pt; border-left: 3px solid #d9c6e6; color: #4b3d58; }
.alerte { margin: 7pt 0; padding: 5pt 10pt; border-left: 4px solid; border-radius: 3px; break-inside: avoid; }
.alerte p { margin: 3pt 0; }
.alerte .titre-alerte { font-weight: bold; }
.alerte-note { border-color: #3b82f6; background: #eef5ff; } .alerte-note .titre-alerte { color: #1d5fd1; }
.alerte-tip { border-color: #1f9d55; background: #edf9f1; } .alerte-tip .titre-alerte { color: #157a41; }
.alerte-important { border-color: #8b5cf6; background: #f4efff; } .alerte-important .titre-alerte { color: #6d3fd8; }
.alerte-warning { border-color: #d99a06; background: #fff7e4; } .alerte-warning .titre-alerte { color: #a87400; }
.alerte-caution { border-color: #dc2626; background: #fff0f0; } .alerte-caution .titre-alerte { color: #b91c1c; }
.replie { margin: 6pt 0; padding: 4pt 10pt; border: 1px solid #e6d9ee; border-radius: 4px; break-inside: avoid; }
.replie > .titre-replie { font-weight: bold; color: #3b1660; margin: 2pt 0; }
ul.task-list { list-style: none; padding-left: 1.2em; }
.document { break-before: page; }
.document:first-of-type { break-before: auto; }
.bandeau-annexe { font-size: 9pt; letter-spacing: 1px; text-transform: uppercase; color: #b0287a; margin-bottom: 2pt; }
.sommaire { break-before: page; }
.sommaire ol { line-height: 1.7; list-style: none; padding-left: 1.2em; }
.mise-a-jour { color: #8a7a96; font-size: 8.5pt; }
.note-diagramme { color: #8a7a96; font-size: 8.5pt; font-style: italic; }
"""


def identifiant(chemin):
    """Préfixe unique d'un document, pour que ses ancres ne se mélangent pas avec celles des autres."""
    return re.sub(r"[^a-z0-9]+", "-", chemin.lower().replace(".md", "")).strip("-")


def en_html(chemin):
    with open(os.path.join(RACINE, chemin), encoding="utf-8") as f:
        texte = f.read()
    resultat = subprocess.run(["pandoc", "-f", "gfm", "-t", "html5", "--wrap=none"],
                              input=texte, capture_output=True, text=True, check=True)
    return resultat.stdout


def mettre_en_forme(page):
    """Encadrés GitHub ([!NOTE]…) et blocs repliables (<details>) : version imprimable."""
    def alerte(m):
        type_ = m.group(1)
        return f'<div class="alerte alerte-{type_.lower()}"><p class="titre-alerte">{ALERTES[type_]}</p><p>'
    morceaux = re.split(r"(<blockquote>\s*<p>\[!(?:NOTE|TIP|IMPORTANT|WARNING|CAUTION)\]\s*(?:<br\s*/?>)?\s*)", page)
    resultat = morceaux[0]
    for k in range(1, len(morceaux), 2):
        ouverture, suite = morceaux[k], morceaux[k + 1]
        resultat += re.sub(r"<blockquote>\s*<p>\[!(\w+)\]\s*(?:<br\s*/?>)?\s*", alerte, ouverture)
        resultat += suite.replace("</blockquote>", "</div>", 1)
    page = resultat
    page = re.sub(r"<details>\s*<summary>(.*?)</summary>", r'<div class="replie"><p class="titre-replie">\1</p>', page, flags=re.S)
    page = page.replace("</details>", "</div>")
    page = re.sub(r'(<pre class="mermaid">)', r'<p class="note-diagramme">Diagramme (affiché en image sur GitHub) :</p>\1', page)
    return page


def corriger_liens(page, chemin, documents, problemes):
    dossier = os.path.dirname(chemin)
    prefixe = identifiant(chemin)

    def ancre(m):
        return f'id="{prefixe}--{m.group(1)}"'

    def lien(m):
        cible = html.unescape(m.group(1))
        if re.match(r"^(https?:|mailto:)", cible):
            return m.group(0)
        fichier, _, section = cible.partition("#")
        section = urllib.parse.unquote(section)
        if not fichier:
            nouvelle = f"#{prefixe}--{section}"
        else:
            cible_fichier = os.path.normpath(os.path.join(dossier, urllib.parse.unquote(fichier)))
            if cible_fichier in documents:
                nouvelle = f"#{identifiant(cible_fichier)}" + (f"--{section}" if section else "")
            elif os.path.exists(os.path.join(RACINE, cible_fichier)) or cible_fichier == "docs/sujet.pdf":
                genre = "tree" if os.path.isdir(os.path.join(RACINE, cible_fichier)) else "blob"
                nouvelle = f"{DEPOT_GITHUB}/{genre}/main/{urllib.parse.quote(cible_fichier)}"
            else:
                problemes.append(f"{chemin} : lien vers un fichier absent ({cible})")
                return m.group(0)
        return f'href="{html.escape(nouvelle)}"'

    def image(m):
        source = html.unescape(m.group(1))
        if re.match(r"^https?:", source):
            return m.group(0)
        absolu = os.path.join(RACINE, os.path.normpath(os.path.join(dossier, source)))
        return f'src="file://{urllib.parse.quote(absolu)}"'

    page = re.sub(r'id="([^"]+)"', ancre, page)
    page = re.sub(r'href="([^"]+)"', lien, page)
    page = re.sub(r'src="([^"]+)"', image, page)
    return page


def sommaire(sections_readme):
    lignes = ['<section class="sommaire"><h2 id="sommaire">Sommaire</h2><ol>']
    lignes.append(f'<li><a href="#{identifiant("README.md")}">Le sujet</a><ol>')
    for ancre_section, titre in sections_readme:
        lignes.append(f'<li><a href="#{ancre_section}">{titre}</a></li>')
    lignes.append("</ol></li>")
    for numero, (chemin, intitule) in enumerate(DOCUMENTS[1:]):
        lignes.append(f'<li>Annexe {chr(65 + numero)} : <a href="#{identifiant(chemin)}">{intitule}</a></li>')
    lignes.append("</ol></section>")
    return "\n".join(lignes)


def main():
    chrome = shutil.which("google-chrome") or shutil.which("chromium") or shutil.which("chromium-browser")
    if not chrome or not shutil.which("pandoc"):
        sys.exit("Il faut pandoc et Google Chrome (ou Chromium).")
    documents = {chemin for chemin, _ in DOCUMENTS}
    problemes = []
    corps = []
    sections_readme = []
    for numero, (chemin, intitule) in enumerate(DOCUMENTS):
        page = corriger_liens(mettre_en_forme(en_html(chemin)), chemin, documents, problemes)
        if numero == 0:
            sections_readme = [(a, re.sub(r"<[^>]+>", "", t)) for a, t in re.findall(r'<h2 id="([^"]+)">(.*?)</h2>', page)]
            date = datetime.date.today().strftime("%d/%m/%Y")
            entete = (f'<p class="mise-a-jour">Version du {date}. La version à jour est sur GitHub : '
                      f'<a href="{DEPOT_GITHUB}">{DEPOT_GITHUB}</a> (ou dans le dépôt de votre équipe).</p>')
            # le sommaire se place juste avant la première partie (§ 1)
            premiere = re.search(r'<p><img[^>]*bandeaux/01', page)
            coupure = premiere.start() if premiere else 0
            page = page[:coupure] + entete + sommaire(sections_readme) + page[coupure:]
            corps.append(f'<section class="document" id="{identifiant(chemin)}">{page}</section>')
        else:
            corps.append(f'<section class="document" id="{identifiant(chemin)}">'
                         f'<p class="bandeau-annexe">Annexe {chr(64 + numero)}</p>{page}</section>')
    document = ('<!DOCTYPE html><html lang="fr"><head><meta charset="utf-8">'
                f'<title>Vice Circuit — sujet et annexes</title><style>{CSS}</style></head><body>'
                + "\n".join(corps) + "</body></html>")

    # chaque lien interne doit mener à une ancre qui existe
    ancres = set(re.findall(r'id="([^"]+)"', document))
    for cible in re.findall(r'href="#([^"]+)"', document):
        if html.unescape(cible) not in ancres:
            problemes.append(f"lien interne sans destination : #{html.unescape(cible)}")

    with tempfile.TemporaryDirectory() as dossier:
        fichier_html = os.path.join(dossier, "sujet.html")
        with open(fichier_html, "w", encoding="utf-8") as f:
            f.write(document)
        subprocess.run([chrome, "--headless=new", "--no-sandbox", "--disable-gpu", "--no-pdf-header-footer",
                        "--generate-pdf-document-outline", f"--print-to-pdf={SORTIE}", "file://" + fichier_html],
                       check=True, capture_output=True)
    print(SORTIE)
    for probleme in problemes:
        print("ATTENTION :", probleme)
    sys.exit(1 if problemes else 0)


if __name__ == "__main__":
    main()

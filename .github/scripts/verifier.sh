#!/usr/bin/env bash
# Vérification du projet, utilisée par GitHub Actions.
#   1. Compile chaque fichier tests/test_*.c avec toute la logique (logique/*.c), SANS Allegro.
#      Ne lance que les tests des blocs COMMENCÉS (ligne « Blocs commencés : » de PROGRESSION.md),
#      plus les tests marqués « Bloc vérifié : toujours ».
#   2. Si Allegro est installé, vérifie que le jeu complet compile.
# Code de retour : 0 si tout est bon, 1 sinon.
# Chez vous (Git Bash, macOS, Linux) : bash .github/scripts/verifier.sh
# Pour tout lancer, quel que soit PROGRESSION.md : TOUS_LES_BLOCS=1 bash .github/scripts/verifier.sh

set -u
shopt -s nullglob

OPTIONS="-std=c99 -Wall -Wextra -g"
SORTIE="build_ci"
mkdir -p "$SORTIE"

logique=(logique/*.c)
tests=(tests/test_*.c)
echec=0

# Les blocs commencés, par exemple « A B C »
commences=$(sed -n 's/^Blocs commencés *: *//p' PROGRESSION.md 2>/dev/null | head -n 1)
if [ "${TOUS_LES_BLOCS:-0}" = "1" ]; then
  commences="A B C D E F G"
fi
echo "Blocs commencés : ${commences:-aucun}"

# ---------- 0. Le code compile-t-il sans avertissement ? ----------
echo ""
echo "=== Compilation de la logique (sans avertissement) ==="
if gcc $OPTIONS -Werror -fsyntax-only -I logique "${logique[@]}"; then
  echo "✅ La logique compile sans avertissement"
else
  echo "❌ La logique ne compile pas, ou avec des avertissements (lisez les messages de gcc ci-dessus)"
  echec=1
fi

# ---------- 1. Tests de la logique ----------
for fichier in "${tests[@]}"; do
  nom=$(basename "$fichier" .c)
  bloc=$(sed -n 's/.*Bloc vérifié : \([A-Za-z]*\).*/\1/p' "$fichier" | head -n 1)
  if [ "$bloc" != "toujours" ] && [[ " $commences " != *" $bloc "* ]]; then
    echo ""
    echo "⏭️  $nom : bloc $bloc pas encore commencé (voir PROGRESSION.md)"
    continue
  fi
  echo ""
  echo "=== $nom (bloc $bloc) ==="
  if ! gcc $OPTIONS -I logique -I tests "${logique[@]}" "$fichier" -o "$SORTIE/$nom" -lm; then
    echo "❌ $nom : ERREUR DE COMPILATION (lisez les messages de gcc ci-dessus)"
    echec=1
    continue
  fi
  # Au plus 5 minutes par fichier de tests (une boucle sans fin dans une fonction ne bloque pas tout)
  if command -v timeout >/dev/null; then lancer=(timeout 300 "./$SORTIE/$nom"); else lancer=("./$SORTIE/$nom"); fi
  "${lancer[@]}"
  code=$?
  if [ $code -eq 0 ]; then
    echo "✅ $nom : tous les tests passent"
  elif [ $code -eq 124 ]; then
    echo "❌ $nom : trop long, arrêté au bout de 5 minutes (une boucle sans fin ?)"
    echec=1
  else
    echo "❌ $nom : des tests échouent (détails ci-dessus)"
    echec=1
  fi
done

# ---------- 2. Compilation du jeu complet ----------
moteur=(moteur/*.c)
if [ -f main.c ] && [ ${#moteur[@]} -gt 0 ] && command -v pkg-config >/dev/null && pkg-config --exists allegro-5; then
  modules=()
  for m in allegro-5 allegro_main-5 allegro_primitives-5 allegro_image-5 allegro_font-5 allegro_ttf-5; do
    pkg-config --exists "$m" && modules+=("$m")
  done
  echo ""
  echo "=== Compilation du jeu complet ==="
  # shellcheck disable=SC2046
  if gcc $OPTIONS -I logique -I moteur main.c "${moteur[@]}" "${logique[@]}" -o "$SORTIE/jeu" \
       $(pkg-config --cflags --libs "${modules[@]}") -lm; then
    echo "✅ Le jeu compile"
  else
    echo "❌ Le jeu ne compile pas"
    echec=1
  fi
fi

echo ""
if [ $echec -eq 0 ]; then
  echo "🎉 Vérification réussie"
else
  echo "⛔ Vérification échouée"
fi
exit $echec

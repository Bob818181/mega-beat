#!/bin/sh
# Avvia una ROM in BlastEm su uno schermo virtuale (Xvfb), aspetta e salva una schermata.
# Uso: tools/blastem_shot.sh ROM OUT.png [SECONDI]
set -e
ROM=$(realpath "$1"); OUT=$(realpath -m "$2"); WAIT=${3:-5}
BH=$(realpath -m "$(dirname "$0")/../build/blastem_home")
mkdir -p "$BH/.config/blastem"
# configurazione per l'uso senza monitor: niente OpenGL (vsync resta off; l'audio va sul driver fittizio di SDL)
sed -e 's/^\(\s*\)gl on/\1gl off/' /etc/blastem/default.cfg > "$BH/.config/blastem/blastem.cfg"
HOME="$BH" SDL_AUDIODRIVER=dummy timeout $((WAIT + 20)) xvfb-run -a -s "-screen 0 640x480x24" sh -c "
  /usr/games/blastem -g '$ROM' 640 480 > '$BH/blastem.log' 2>&1 & P=\$!
  sleep $WAIT
  import -window root '$OUT'
  kill \$P 2>/dev/null; wait \$P 2>/dev/null; true"
echo "$OUT"

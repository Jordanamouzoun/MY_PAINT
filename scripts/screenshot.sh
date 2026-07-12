#!/bin/sh
# =============================================================================
#  Headless screenshot.
#  Runs my_paint on a virtual X server and captures its framebuffer to a PNG.
#
#  Usage (inside the container):  scripts/screenshot.sh [output.png]
# =============================================================================
set -e

OUT="${1:-my_paint_screenshot.png}"
cd "$(dirname "$0")/.."

export DISPLAY=:99
Xvfb "$DISPLAY" -screen 0 1920x1080x24 >/dev/null 2>&1 &
i=0
while [ "$i" -lt 50 ]; do
    xdpyinfo >/dev/null 2>&1 && break
    i=$((i + 1)); sleep 0.1
done

./my_paint &
APP=$!
sleep 3
import -window root "$OUT" 2>/dev/null || xwd -root -silent | convert xwd:- "$OUT"
xdotool search --name myPaint windowclose >/dev/null 2>&1 || kill "$APP" 2>/dev/null || true
wait "$APP" 2>/dev/null || true
echo "Saved $OUT"

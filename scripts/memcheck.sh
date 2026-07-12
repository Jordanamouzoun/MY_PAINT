#!/bin/sh
# =============================================================================
#  Headless memory check.
#  Starts a virtual X server, launches my_paint under a memory tool, closes
#  the window cleanly after a few seconds so the normal teardown path runs,
#  and prints the report.
#
#  Usage (inside the container):
#     scripts/memcheck.sh [asan|valgrind] [seconds-up]
# =============================================================================
set -e

TOOL="${1:-asan}"
UPTIME="${2:-4}"
cd "$(dirname "$0")/.."

export DISPLAY=:99
Xvfb "$DISPLAY" -screen 0 1920x1080x24 >/dev/null 2>&1 &
i=0
while [ "$i" -lt 50 ]; do
    xdpyinfo >/dev/null 2>&1 && break
    i=$((i + 1)); sleep 0.1
done

# Close the window after the app has had time to open and render.
( sleep "$UPTIME"
  xdotool search --name myPaint windowclose >/dev/null 2>&1 || true ) &

if [ "$TOOL" = valgrind ]; then
    make re >/dev/null
    echo ">>> Running under Valgrind (this is slow) ..."
    exec valgrind --leak-check=full --show-leak-kinds=definite,indirect \
        --errors-for-leak-kinds=definite,indirect --error-exitcode=1 ./my_paint
else
    make debug >/dev/null 2>&1
    echo ">>> Running under AddressSanitizer/LeakSanitizer ..."
    export ASAN_OPTIONS=detect_leaks=1:abort_on_error=0
    exec ./my_paint
fi

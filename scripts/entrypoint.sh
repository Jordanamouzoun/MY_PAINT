#!/bin/sh
# =============================================================================
#  Container entrypoint.
#  Uses the X server pointed to by $DISPLAY when it is reachable (e.g. a host
#  display forwarded into the container); otherwise starts a virtual X server
#  (Xvfb) so the GUI can run fully headless. Then execs the requested command.
# =============================================================================
set -e

if ! xdpyinfo >/dev/null 2>&1; then
    : "${DISPLAY:=:99}"
    export DISPLAY
    Xvfb "$DISPLAY" -screen 0 1920x1080x24 >/dev/null 2>&1 &
    i=0
    while [ "$i" -lt 50 ]; do
        xdpyinfo >/dev/null 2>&1 && break
        i=$((i + 1))
        sleep 0.1
    done
fi

exec "$@"

#!/bin/sh
# =============================================================================
#  Build the image and run my_paint on the host's X server.
#  Works on a Linux host running X11/Xorg (the most common case). For Wayland,
#  run through XWayland or use the headless helpers instead.
# =============================================================================
set -e

cd "$(dirname "$0")/.."
docker build -t my_paint .
xhost +local:docker >/dev/null 2>&1 || true
exec docker run --rm -it \
    -e DISPLAY="$DISPLAY" \
    -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
    my_paint

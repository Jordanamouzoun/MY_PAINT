# =============================================================================
#  my_paint -- reproducible build & run environment
# =============================================================================
#  A single image that can build the project, run it (against a real X server
#  forwarded from the host, or a virtual one), and run the memory checks.
#
#  Build:  docker build -t my_paint .
#  Run:    see README.md / docker-compose.yml / scripts/*.sh
# =============================================================================
FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

# Build toolchain + CSFML (dev headers and runtime) + a virtual X server and
# the small utilities used by the headless run / screenshot / memcheck scripts.
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        make \
        libcsfml-dev \
        xvfb \
        x11-utils \
        xauth \
        xdotool \
        imagemagick \
        valgrind \
        ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

# Build once at image-build time so `docker run` starts instantly.
RUN make re

# Virtual display used by the headless helpers; overridden when a host X
# socket is forwarded in.
ENV DISPLAY=:99

COPY scripts/entrypoint.sh /usr/local/bin/entrypoint.sh
RUN chmod +x /usr/local/bin/entrypoint.sh

ENTRYPOINT ["/usr/local/bin/entrypoint.sh"]
CMD ["./my_paint"]

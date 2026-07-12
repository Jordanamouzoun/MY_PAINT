##
## EPITECH PROJECT, 2023
## my_paint
## File description:
## Build rules for the my_paint picture editor (binary, clean, fclean, re).
##

NAME        =   my_paint

CC          ?=  gcc

SRC_DIR     =   src
OBJ_DIR     =   build
INC_DIR     =   include

SRC         =   $(SRC_DIR)/main.c          \
                $(SRC_DIR)/create_window.c \
                $(SRC_DIR)/window.c        \
                $(SRC_DIR)/call.c          \
                $(SRC_DIR)/help_event.c    \
                $(SRC_DIR)/destroy.c       \
                $(SRC_DIR)/events.c        \
                $(SRC_DIR)/display.c       \
                $(SRC_DIR)/display2.c      \
                $(SRC_DIR)/cursor.c        \
                $(SRC_DIR)/outils.c        \
                $(SRC_DIR)/text.c          \
                $(SRC_DIR)/colors.c        \
                $(SRC_DIR)/create.c        \
                $(SRC_DIR)/size.c          \
                $(SRC_DIR)/new_file.c      \
                $(SRC_DIR)/rectangle.c     \
                $(SRC_DIR)/button.c        \
                $(SRC_DIR)/help_button.c   \
                $(SRC_DIR)/color.c         \
                $(SRC_DIR)/scan.c          \
                $(SRC_DIR)/scan2.c         \
                $(SRC_DIR)/open.c          \
                $(SRC_DIR)/file_button.c

OBJ         =   $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Every library source (everything but main.c); used by the `memtest` target.
LIB_SRC     =   $(filter-out $(SRC_DIR)/main.c,$(SRC))

# Mandatory flags. `override ... +=` guarantees they are kept even when the
# caller passes their own CFLAGS/CPPFLAGS (e.g. `make CFLAGS=-O2`).
# -Wno-deprecated-declarations silences a warning emitted by CSFML's own
# <SFML/Window/Event.h> header (sfMouseWheelEvent), which we cannot fix.
override CPPFLAGS   +=  -I$(INC_DIR)
override CFLAGS     +=  -std=gnu11 -Wall -Wextra -Wno-deprecated-declarations

LDLIBS      =   -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDFLAGS) $(LDLIBS)

# Rebuild every object when the single public header changes.
$(OBJ): $(INC_DIR)/paint.h

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME) mem_test

re: fclean all

# Convenience: build (if needed) and launch the editor.
run: $(NAME)
	./$(NAME)

# ---------------------------------------------------------------------------
# Quality / debugging builds (project-specific, kept in sync with the docs)
#
# `make strict`   -> the normal build promoted to -Werror (CI-grade).
# `make debug`    -> -g3 + Address/UB sanitizers.
# `make memtest`  -> headless memory test under ASan/LSan/UBSan (no display).
# ---------------------------------------------------------------------------
strict: CFLAGS += -Werror
strict: re

debug: CFLAGS += -g3 -fsanitize=address,undefined
debug: LDFLAGS += -fsanitize=address,undefined
debug: re

memtest:
	$(CC) -g3 -fsanitize=address,undefined $(CPPFLAGS) \
		$(LIB_SRC) tests/mem_test.c -o mem_test $(LDLIBS)
	ASAN_OPTIONS=detect_leaks=1 ./mem_test

# ---------------------------------------------------------------------------
# Docker convenience
#
# `make docker`        -> build the image and run the editor with the host display.
# `make docker-build`  -> just build the image.
# `make docker-run`    -> run the ALREADY-built image (no rebuild); fast launch.
# `make docker-clean`  -> remove the my_paint image to free the disk space.
#
# Two things make Docker fiddly on some setups and are handled automatically:
#   * A remote/SSH Docker *context* can hijack the build; DOCKER_CONTEXT pins
#     the local daemon (override with `make docker DOCKER_CONTEXT=<name>`).
#   * If your user is not in the `docker` group, the socket needs root, so the
#     recipe transparently falls back to `sudo` (you may be asked for your
#     password).
# ---------------------------------------------------------------------------
DOCKER_CONTEXT  ?=  default
IMAGE           ?=  my_paint:latest
# Lazily-evaluated: only runs when a docker target is actually invoked, so it
# never slows down a normal `make`.
DOCKER          =   $(shell docker --context $(DOCKER_CONTEXT) info >/dev/null 2>&1 \
                        || echo sudo) docker --context $(DOCKER_CONTEXT)

docker-build:
	$(DOCKER) build -t $(IMAGE) .

# Build the image, then hand over to `docker-run` (as a sub-make so the run
# always happens *after* the build finishes, even under `make -j`).
docker: docker-build
	@$(MAKE) --no-print-directory docker-run

# Run the already-built image directly -- no rebuild, so it launches instantly.
# The leading `-` lets Ctrl-C (the container exiting on SIGINT) end the run
# without make reporting a scary "Error 1". The host X socket is mounted so the
# GUI can display; my_paint has no sound, so no audio device is forwarded.
docker-run:
	@$(DOCKER) image inspect $(IMAGE) >/dev/null 2>&1 || { \
		echo "Image '$(IMAGE)' not found -- build it first: make docker-build"; \
		exit 1; }
	-xhost +local: >/dev/null 2>&1 || true
	-$(DOCKER) run --rm \
		-e DISPLAY="$(DISPLAY)" \
		-v /tmp/.X11-unix:/tmp/.X11-unix:rw \
		$(IMAGE)

# Remove the built image to reclaim its disk space (it is rebuilt on the next
# `make docker`). Containers are already ephemeral thanks to `run --rm`, so only
# the image needs cleaning up. The leading `-` ignores "no such image".
docker-clean:
	-$(DOCKER) rmi $(IMAGE)

# ---------------------------------------------------------------------------
# Documentation site (VitePress). Requires a *Linux* Node 18+.
#
# Common WSL trap: the Windows Node (/mnt/c/...) is first on PATH and cannot
# operate on a \\wsl.localhost\... path, which breaks `npm install`. This target
# detects that and tells you how to fix it (install a Linux Node, e.g. via nvm).
# ---------------------------------------------------------------------------
docs:
	@command -v npm >/dev/null 2>&1 || { \
		echo "npm not found. Install a Linux Node 18+ (nvm recommended)."; exit 1; }
	@case "$$(command -v npm)" in /mnt/*) \
		echo "ERROR: '$$(command -v npm)' is the WINDOWS npm; it cannot build a WSL path."; \
		echo "Install a Linux Node inside WSL, e.g. with nvm:"; \
		echo "  curl -o- https://raw.githubusercontent.com/nvm-sh/nvm/v0.40.1/install.sh | bash"; \
		echo "  exec \$$SHELL && nvm install 20"; \
		exit 1 ;; esac
	cd docs && npm install && npm run docs:dev

.PHONY: all clean fclean re run strict debug memtest \
        docker docker-build docker-run docker-clean docs

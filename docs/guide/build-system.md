# Build system

`my_paint` is built with a single `Makefile`. This page documents every
variable and target.

## At a glance

```bash
make            # build ./my_paint (objects land in build/)
make run        # build if needed, then launch
make re         # rebuild from scratch
make clean      # remove build/
make fclean     # remove build/ and the binaries
```

## Layout

| Directory   | Contents                                  |
|-------------|-------------------------------------------|
| `src/`      | C source files (`SRC_DIR`)                |
| `include/`  | `paint.h`, the single public header (`INC_DIR`) |
| `build/`    | Compiled objects (`OBJ_DIR`) — git-ignored |

Each `src/%.c` compiles to `build/%.o`, then all objects link into `my_paint`
at the repository root.

## Variables

| Variable         | Value / meaning                                                     |
|------------------|--------------------------------------------------------------------|
| `NAME`           | `my_paint` — the output binary.                                    |
| `CC`             | `?= gcc` — the compiler; respects a caller-provided `CC`.           |
| `SRC`            | The **explicit** list of source files (deterministic builds).      |
| `OBJ`            | `SRC` mapped into `build/*.o`.                                      |
| `LIB_SRC`        | Every source but `main.c` — used by `memtest`.                     |
| `CPPFLAGS`       | `override += -Iinclude` — the include path is always added.         |
| `CFLAGS`         | `override += -std=gnu11 -Wall -Wextra -Wno-deprecated-declarations`.|
| `LDLIBS`         | `-lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm`. |

::: tip Why `override ... +=`?
It keeps the mandatory flags **even when the caller passes their own**, e.g.
`make CFLAGS=-O2` still builds with `-Wall -Wextra …` plus `-O2`.
`-Wno-deprecated-declarations` silences a warning from CSFML's own
`<SFML/Window/Event.h>` (`sfMouseWheelEvent`) that we cannot fix, so *our* code
can be held to a strict standard without that noise.
:::

## Standard targets

| Target       | Effect                                                              |
|--------------|--------------------------------------------------------------------|
| `all`        | Build `$(NAME)`.                                                    |
| `run`        | `all`, then run `./my_paint`.                                       |
| `clean`      | `rm -rf build/`.                                                    |
| `fclean`     | `clean` + remove `my_paint` and `mem_test`.                        |
| `re`         | `fclean` then `all`.                                                |

The object rule declares the header as a prerequisite
(`$(OBJ): include/paint.h`), so changing `paint.h` rebuilds everything, and it
uses an order-only prerequisite (`| build`) to create the object directory once.

## Quality / debugging targets

| Target      | Effect                                                              |
|-------------|--------------------------------------------------------------------|
| `strict`    | The normal build promoted to `-Werror` (CI-grade).                 |
| `debug`     | `-g3` + AddressSanitizer + UndefinedBehaviorSanitizer.             |
| `memtest`   | Compile `LIB_SRC` + `tests/mem_test.c` under ASan/LSan/UBSan and run it. Works headless — see [FAQ](./faq#how-do-i-know-the-memory-management-is-correct). |

## Docker targets

| Target         | Effect                                                          |
|----------------|-----------------------------------------------------------------|
| `docker-build` | Build the image `my_paint:latest`.                             |
| `docker`       | Build the image, then run the GUI on the host X server.        |
| `docker-run`   | Run the **already-built** image directly — no rebuild, instant launch. Errors clearly if the image is missing (`make docker-build` first). |
| `docker-clean` | Remove the `my_paint:latest` image to reclaim its disk space.  |

Typical workflow: build once, then relaunch instantly as many times as you like.

```bash
make docker-build   # once (or after changing the code)
make docker-run     # every time you want to play -- no rebuild
```

`make docker` is simply the convenience of the two combined (it delegates to
`docker-run` via a sub-make so the run always happens after the build, even
under `make -j`).

::: tip Containers vs image
The GUI runs with `docker run --rm`, so the **container is deleted the moment
you close the app** — nothing accumulates. The **image** (`my_paint:latest`,
~500 MB) stays cached so subsequent runs are instant; `make docker-clean`
removes it when you want the space back (it is rebuilt on the next
`make docker`). Because the container is ephemeral and no volume maps `/app`, a
`my_paint.jpg` saved *inside* the container is lost on exit — run natively
(`make && ./my_paint`) to keep saved images on your machine.
:::

Two environment quirks are handled automatically:

- **Docker context.** A remote/SSH context can hijack the build, so the targets
  pin the local daemon with `--context default`. Override with
  `make docker DOCKER_CONTEXT=<name>`.
- **Permissions.** If your user is not in the `docker` group, the socket needs
  root, so the recipe transparently prepends `sudo` (detected at run time, so a
  plain `make` is never slowed down).

`make docker` also runs `xhost +local:` and mounts `/tmp/.X11-unix` so the
window can display. `my_paint` has no sound, so no audio device is forwarded.

## Documentation target

`make docs` installs the VitePress dependencies and starts the dev server. It
guards against a common WSL trap: if the `npm` first on `PATH` is the **Windows**
one (`/mnt/c/...`), it cannot operate on a WSL path and `npm install` breaks —
the target detects this and tells you to install a Linux Node (e.g. via `nvm`).

## Building against a non-standard CSFML

Because `CPPFLAGS`/`LDLIBS` are honoured, you can point the build at a CSFML
installed in a custom prefix without editing the Makefile:

```bash
make CPPFLAGS="-I/opt/csfml/include" \
     LDLIBS="-L/opt/csfml/lib -Wl,-rpath,/opt/csfml/lib \
             -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -lm"
```

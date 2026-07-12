# Build & run

## Get the source

The project lives on GitHub at
[github.com/Jordanamouzoun/MY_PAINT](https://github.com/Jordanamouzoun/MY_PAINT):

```bash
git clone https://github.com/Jordanamouzoun/MY_PAINT.git
cd MY_PAINT
```

## Dependencies

- **gcc** (or clang) and **make**
- **CSFML ≥ 2.5** (graphics, window, system, audio) — Debian/Ubuntu package
  `libcsfml-dev`
- An **X11 display** to show the window

## Native build

On Debian/Ubuntu:

```bash
sudo apt-get update
sudo apt-get install -y build-essential libcsfml-dev

make            # produces ./my_paint
./my_paint      # run from the repository root
```

::: warning Run from the repository root
All assets are resolved relative to the current working directory
(`assets/icons/…`, `assets/fonts/paint.otf`, `assets/help.txt`). Start
`./my_paint` from the project root so it can find them. The saved image
`my_paint.jpg` is written to the working directory too.
:::

## Docker (recommended for a clean environment)

The image bundles the compiler, CSFML and a virtual X server.

```bash
docker build -t my_paint .

# Interactive GUI on a Linux host running X11:
xhost +local:docker
docker run --rm -it \
    -e DISPLAY="$DISPLAY" \
    -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
    my_paint
```

Or with **docker compose**:

```bash
xhost +local:docker
docker compose run --rm my_paint            # GUI
docker compose run --rm my_paint-memcheck   # headless AddressSanitizer run
```

## Make targets

Objects are compiled into `build/`. The full reference — variables, flags and
the Docker/docs helpers — is on the [Build system](./build-system) page.

| Target              | What it does                                                    |
|---------------------|-----------------------------------------------------------------|
| `make`              | Build `./my_paint`                                              |
| `make re`           | Rebuild from scratch                                            |
| `make clean`        | Remove the `build/` object directory                          |
| `make fclean`       | Remove `build/` and the binaries                             |
| `make run`          | Build (if needed) and launch the editor                       |
| `make strict`       | Build with `-Werror` (SFML header deprecations silenced)      |
| `make debug`        | Build with `-g3` + Address/UB sanitizers                     |
| `make memtest`      | Run the headless memory test under ASan/LSan/UBSan            |
| `make docker`       | Build the image and run the GUI on the host display           |
| `make docker-build` | Just build the Docker image                                   |
| `make docs`         | Serve this documentation locally                              |

## Verifying memory safety

`make memtest` builds `tests/mem_test.c` against the sanitized project sources
and runs it. It exercises the button table, the file-browser list, the
`verif_image` bounds check and the string helpers — all display-independent —
so it works with **no X display**:

```bash
make memtest
# ...
# ALL MEMORY TESTS COMPLETED
```

For a full run of the GUI under a memory tool, use the container helper (it
starts a virtual display, launches the app, closes it cleanly and prints the
report):

```bash
docker compose run --rm my_paint-memcheck        # AddressSanitizer
# or, inside the container:
scripts/memcheck.sh valgrind                      # Valgrind
```

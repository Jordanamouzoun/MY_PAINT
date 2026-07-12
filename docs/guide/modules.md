# Modules

Each source file owns one cohesive slice of the program. They all include the
single public header, `include/paint.h`.

## `include/paint.h`

The one public header. It defines:

- **Constants** — `SUCCESS` (0), `ERROR` (84), `MAX_POINTS`, the `PUT_ERR()`
  helper macro and the asset-path macros (`ASSET_ICON`, `ASSET_FONT`,
  `ASSET_HELP_TEXT`, `OUTPUT_IMAGE`).
- **Types** — `win_t`, `tab_button_t`, `button_s_t`, `menu_t`, `help_t`,
  `lis_t` and the `e_gui_state` enum (see [Data structures](./structures)).
- **All function prototypes**, grouped by concern.

## Program lifecycle

| File                  | Responsibility                                                    |
|-----------------------|-------------------------------------------------------------------|
| `src/main.c`          | Entry point; returns `crt_window()`'s status (0 / 84).           |
| `src/create_window.c` | Allocation, the main loop (`run_loop`) and top-level error handling. |
| `src/window.c`        | `help_paint()` (setup orchestration), `help2()`, `help_crt_window()` (add points). |
| `src/call.c`          | `call2()` — builds the 12-entry button table and the circles.    |
| `src/help_event.c`    | `call()` (create the window), `even()` (poll events), `events()` (selection). |
| `src/destroy.c`       | Full teardown of the object graph (`destroy`, `destroy_points`).  |

## Tools, widgets and assets

| File                | Responsibility                                                      |
|---------------------|---------------------------------------------------------------------|
| `src/outils.c`      | `make_icon()` icon loader, cursor-texture preload, toolbar setup.   |
| `src/cursor.c`      | `actu_tool()` — the mouse-following cursor sprite.                  |
| `src/text.c`        | Menu-bar font + texts (`setting_text`).                            |
| `src/colors.c`      | Palette circles (`circle_create`), circle factories.               |
| `src/create.c`      | Eraser size/shape sub-menu and the Open/Save/Help dispatch.         |
| `src/size.c`        | `size_pen()` — pencil size sub-menu.                               |
| `src/new_file.c`    | `new_file()` — clear the canvas.                                   |
| `src/rectangle.c`   | `create_rectangle()` factory.                                     |
| `src/button.c`      | Button creation and hit-testing (`init_button`, `verif_click`, `verif_hover`, `setting_size`, `setting_color`). |
| `src/help_button.c` | The Help sub-window and `load_file_in_mem()`.                      |

## Rendering

| File               | Responsibility                                                    |
|--------------------|-------------------------------------------------------------------|
| `src/events.c`     | `display()` (the frame), `help_display()`, `help_events()`, `help_events2()`. |
| `src/display.c`    | `display1()` — buttons and tool sub-menus.                       |
| `src/display2.c`   | `display2()` — Save button + Help launcher.                     |
| `src/file_button.c`| `verif_hovering()` — rectangle hit-test.                        |

## Colours and image import

| File            | Responsibility                                                       |
|-----------------|----------------------------------------------------------------------|
| `src/color.c`   | `creat_color()`, `verif_image()`, `draw_image()`, `verif_color()`.   |

## File browser and helpers

| File            | Responsibility                                                       |
|-----------------|----------------------------------------------------------------------|
| `src/scan.c`    | The Open file-browser window (`scan`, list build/free).             |
| `src/scan2.c`   | `help_scan()` — draw the file list.                                 |
| `src/open.c`    | Directory listing + string helpers (`show2`, `add_fin`, `setting_file`, `my_strlen`, `my_strdup`). |

## Tests

| File                | Responsibility                                                    |
|---------------------|-------------------------------------------------------------------|
| `tests/mem_test.c`  | Headless ASan/LSan/UBSan harness for the display-independent paths. |

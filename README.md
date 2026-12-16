# raylib-ui-template

A starting point for new C++20 [raylib](https://www.raylib.com/) projects. It bundles raylib 5.5, the [raylib-cpp](https://github.com/RobLoach/raylib-cpp) headers and my UI widget library. `src/main.cpp` opens a window with a 2D camera, a tabbed settings panel and a right-click menu, so a new project starts from something that already runs.

## Quick start

```bash
git clone https://github.com/gecarval/raylib-ui-template.git my-project
cd my-project
rm -rf .git && git init      # start your own history
make -j"$(nproc)" run
```

You can also press **Use this template** on GitHub to create a new repository from it.

> **Requirements:** `g++` with C++20, `make`, and a Linux desktop with OpenGL 3.3 (X11, or Wayland through XWayland). raylib is linked statically from `lib/`, so nothing else needs installing.

## The example

| Input | Action |
|---|---|
| Left drag (outside the UI) | pan the camera |
| Mouse wheel | zoom around the cursor |
| Right click | open the context menu |
| Panel title bar / corner grip | move / scale the panel |
| Click a slider's number | type an exact value (Enter applies, Esc cancels) |

The panel shows every widget: `TabBar` pages, `Slider`, `Dropdown`, `Label`, `Checkbox` and `Button`. The widgets live in an `Interface` class whose callbacks read and write a plain `Scene` struct. Replace `Scene` with your own state and keep the pattern.

## Layout

```
├── src/main.cpp         your code starts here
├── classes/core/        Object, the base class of every widget
├── classes/ui/          the UI library (see classes/ui/README.md)
├── include/             raylib.h, raymath.h, rlgl.h and the raylib-cpp headers
├── lib/libraylib.a      raylib 5.5, static
├── licenses/            raylib and raylib-cpp licenses (zlib)
├── .clang-format        style used by clangd / clang-format
└── compile_flags.txt    include paths for clangd
```

## Building

| Target | What it does |
|---|---|
| `make` | build `./app` |
| `make run` | build and run |
| `make ui` | build only the UI library, `build/libui.a` |
| `make re` / `make clean` / `make fclean` | rebuild / remove build files / also remove `./app` |
| `make debug` | run under Valgrind |

To add a source file, list it in `SRC` in the `Makefile`. Header dependencies are tracked automatically. Rename the binary with `NAME`. New folders also go in `INC_FLAGS` and `compile_flags.txt`.

## UI library

How the widgets, `Focus` and `FlexBox` layout work, plus how to write your own widget: [`classes/ui/README.md`](classes/ui/README.md).

## License

The template and the UI library are under the [MIT License](LICENSE). raylib and raylib-cpp are under the zlib/libpng license; see [`licenses/`](licenses/).

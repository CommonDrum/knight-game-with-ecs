# mech-blade

Tactical grid game in C / raylib.

## Build

```
make          # debug build (default): -g3 -O0 with ASan/UBSan
make release  # -O2 -DNDEBUG
make run      # build debug and run
make clean
```

Needs `raylib` installed (`pacman -S raylib`).

`make cdb` regenerates `compile_commands.json` for clangd (needs `bear`, optional).

## Controls

- `1` — select archer
- `2` — select sword
- Left-click on grid — place selected unit

## Layout

```
src/main.c     — game loop
src/game.{h,c} — GameState struct + global `game` + InitGame()
src/input.c    — HandleInput()
src/ai.c       — UpdateAI()
src/grid.c     — grid drawing + cell math
src/render.c   — unit/icon drawing
src/unit.c    — Unit type + attributes
lib/raygui.h   — vendored single-header GUI library
```

All shared state lives in the single global `game` (declared in `game.h`).
Any module can read or write it directly.

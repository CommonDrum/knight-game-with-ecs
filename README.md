# mech-blade

Tactical grid game in C / raylib.

## Build

```
make            # debug build (default): -g3 -O0 -fsanitize=address,undefined
make release    # -O2 -DNDEBUG
make run        # build debug and run
make format     # clang-format -i src/*.{c,h}   (needs clang-format)
make cdb        # regenerate compile_commands.json for clangd  (needs bear)
make clean
```

Debug binary lands in `build/debug/mech-blade`, release in `build/release/mech-blade`.

Requires `raylib` installed system-wide (`pacman -S raylib`). `bear` and `clang-format` are
optional and only needed for the `cdb` and `format` targets.

## Controls

| Key | Action |
|---|---|
| `1` | Select archer |
| `2` | Select sword |
| Left-click on grid | Place selected unit on highlighted cell |

## Layout

```
src/main.c                 — platform shell / game loop
src/game.{h,c}             — GameState struct + Init/Shutdown
src/screen_gameplay.{h,c}  — the sole screen (update + draw)
src/grid.{h,c}             — grid geometry helpers + drawing
src/input.{h,c}            — HandleInput(GameState*)
src/ai.{h,c}               — UpdateAI(GameState*)
src/unit.{h,c}             — Unit type + attributes
lib/raygui.h               — vendored single-header GUI library
```

All state lives in one `GameState` struct passed by pointer — no globals.

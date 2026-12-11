# Beat 'em up (C++ / SDL2)

A 2.5D side-scrolling beat 'em up written in C++ with **SDL2**. Fight vampires on a scrolling stage using attacks, dashes and key combos.

Created as a project for *Basics of Computer Programming* at Gdańsk University of Technology.

## Gameplay

- The stage is wider than the screen and the **camera follows the player**.
- **2.5D depth:** characters get bigger as they move down the screen and smaller as they move up.
- **Enemies:**
  - **Vampire (boss)** – follows the player. Defeat it to win.
  - **Fast vampire** – patrols up and down and suddenly charges horizontally; getting hit stuns you for 1 second.
- **Score multiplier:** every hit you land without taking damage raises the multiplier. While it is above 1 your attacks deal double damage; getting hit resets it.
- Health bars for the player and the boss are shown at the top. Results are appended to `wyniki.txt`.

## Controls

| Key | Action |
|---|---|
| `W` `A` `S` `D` / arrows | Move |
| `Space` | Jump |
| `E` | Light attack |
| `R` | Heavy attack |
| `O` | Developer mode (shows the combo buffer) |
| `N` | Restart |
| `Esc` | Quit |

## Combos

| Keys | Effect |
|---|---|
| `D` `D` | Dash right |
| `A` `A` | Dash left |
| `E` `E` `E` | Black combo – attack with a special effect |
| `E` `R` `E` | Knight – 2 seconds of invulnerability |

Keys must be pressed within 0.5 s of each other.

## Build and run

Requires SDL2:

```bash
# macOS
brew install sdl2
# Ubuntu / Debian
sudo apt install libsdl2-dev
```

Compile and run from the project folder (the game loads the `.bmp` graphics from it):

```bash
g++ main.cpp -o beat $(sdl2-config --cflags --libs)
./beat
```

## Graphics

All sprites are `.bmp` files loaded with `SDL_LoadBMP`. Character sprite sheets are 6×4 frames (walking) and 8×4 frames (attacks) – one row per direction.

# Raylib DOOM-like MVP (C)

Minimal FPS-style 3D game using raylib. ASCII map, simple collisions, basic enemy AI, hitscan shooting, HUD and minimap.

## Build

Windows (MinGW Makefiles):

1) Configure

```powershell
cmake -G "MinGW Makefiles" -S . -B build
```

2) Build

```powershell
cmake --build build
```

3) Run

```powershell
./build/raylibhelloworld.exe
```

Notes:
- This repo includes `include/` headers and `lib/` with `libraylib.a` and `raylib.dll` for convenience. The CMake copies `raylib.dll` next to the exe if present.

Linux (system raylib):

```bash
sudo apt install build-essential cmake libraylib-dev
cmake -S . -B build
cmake --build build -j
./build/raylibhelloworld
```

## Controls

- F1: Toggle Play mode (locks mouse)
- Mouse: look
- WASD: move, Shift: sprint
- Space: jump / shoot when grounded (mouse left also shoots)

## Map format

ASCII `levels/level1.txt`:

```
##########
#..E....#
#..##...#
#P......#
##########
```

- `#` = wall
- `.` = floor
- `P` = player spawn
- `E` = enemy spawn

## Add new levels

- Create a new file `levels/levelX.txt` with the same ASCII format.
- Update `game.c` to load that file, or add a simple selector.

## Features checklist

- 3D world from ASCII walls: yes
- FPS camera with mouse look: yes
- Collisions with sliding: simple XZ slide
- Enemies: patrol/chase, billboard sprite
- Combat: hitscan + damage, pickups (health/ammo)
- HUD: health, ammo, enemies count + crosshair
- Minimap: top-down render texture
- Audio: placeholder SFX and optional music loop

## Known limitations (MVP)

- Physics and collisions are simple; stairs/ramps are not supported.
- No save/load; single level.
- AI line-of-sight is approximate.
- No real lighting; just colors.

## License

This MVP code is for learning/testing purposes.

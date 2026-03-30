# Space Invaders - Raylib

Classic Space Invaders game built with Raylib.

## Controls

- **← / A**: Move left
- **→ / D**: Move right
- **SPACE / ↑ / W**: Shoot
- **P**: Pause/Resume
- **R**: Restart

## Features

- 4 alien types (8×4 grid)
- 5 waves with increasing difficulty
- Score system (40/20/10/5 pts per alien type)
- Lives system (3 lives)
- Alien shooting back
- Explosion animations
- Smooth score display
- Wave messages

## Build

```bash
clang++ -O2 src/main.c src/game.c src/draw.c -o space_invaders \
    -Wall -Wextra \
    -I$(brew --prefix)/include -L$(brew --prefix)/lib \
    -lraylib -lm
```

## Screenshots

- Space Invaders grid with 4 alien types
- Player ship with engine glow
- Explosion effects
- HUD with score, lives, wave

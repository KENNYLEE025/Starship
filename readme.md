# Kenny Lee - Starship Readme

## Building Projects

To run the starship gold game, launch the exe file called `Starship_Release_x64.exe`.

## Controls

You will have the following controls for the Xbox Controller and for the keyboard.

### Controls - Player Ship - Keyboard

| Key | Description |
| --- | --- |
| `W` | Thrust Forward; hold this button to keep going forward |
| `A` | Rotate Left; hold this button to keep rotating counterclockwise |
| `D` | Rotate Right; hold this button to keep rotating clockwise |
| `Space` | Fire Bullet; hold this button to keep shooting |
| `N` | When in-game, spawns new playership if there are lives remaining |

### Controls - System - Keyboard

| Key | Description |
| --- | --- |
| `F1` | Toggle debug mode |
| `F8` | Hard resets the game (app shuts down, deletes, re-creates, and starts up `m_game` from scratch) |
| `K` | Kill all entities - Developer debug key |
| `N` | When in the Attraction screen, starts a new game |
| `O` | Unpauses the game and advances one frame |
| `P` | Pause/Unpause the game |
| `T` | Slows the game when held down (reduces the game speed to 10% of normal speed) |
| `Space` | When in the Attraction screen, starts a new game |
| `ESC` | If pressed in game, stops the game and goes to the Attraction screen. If pressed in Attraction screen, exits the game and terminates the program. |

#### F1 - Toggle debug mode

- Draws a gray line from Player ship to the other entities
- For each entity:
  - Draw the cosmetic radius in magenta
  - Draw the physics radius in cyan
  - Draw the forward vector in red with the length from the center of the entity to the cosmic radius of the entity
  - Draw the relative-left vector in green with the length from the center of the entity to the cosmic radius of the entity
  - Draw the current velocity vector in yellow

### Controls - Player Ship - Xbox Controller

| Button | Description |
| --- | --- |
| `Thumbstick Left` | Orients and thrusts at the direction the thumbstick is pointing (the magnitude of the thumbstick determines the acceleration) |
| `A Button` | Fire Bullet (or print out error if there are more than 100 bullets in the screen) |

### Controls - System - Xbox Controller

| Button | Description |
| --- | --- |
| `Start Button` | If pressed in game, respawns the player ship if there are more player lives. If pressed in Attraction screen, starts a new game. |
| `A Button` | If pressed in attraction screen, starts a new game. |

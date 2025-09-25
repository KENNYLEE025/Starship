Kenny Lee - Starship Readme


ToDo: 
Finish upgrading wasp icon
Implement XBox controls

Controls - Player Ship
E		- Thrust Forward
S		- Rotate Left
F		- Rotate Right
Space	- Fire Bullet (or print out error if there are more than 20 bullets in the screen)
N		- Spawns new playership if there are more player lives

Controls - System
F1 		- Toggle debug mode 
			Draws a gray line from Player ship to the other entities
			For each entity,
				Draw the cosmetic radius in magenta
				Draw the physics radius in cyan
				Draw the forward vector in red with the length from the center of the entity to the cosmic radius of the entity
				Draw the relative-left vector in green with the length from the center of the entity to the cosmic radius of the entity
				Draw the current velocity vector in yellow
F8		- Hard reset the game (app shuts down, deletes, re-creates, and starts up m_game from scratch)
P		- Pause/Unpause the game
T		- Slows the game when held down (reduces the game speed to 10% of normal speed)
O		- Unpauses the game and advances one frame
N		- When in the Attraction screen, starts a new game
Space   - When in the Attraction screen, starts a new game
ESC		- If pressed in game, stops the game and goes to the Attraction screen.
		  If pressed in Attraction screen, exits the game and terminates the program. 

Notes
- You can fire up to 100 bullets at a time before an error pops up
- Debris spawn count is capped at 500
- Q key is no longer the way to quit the program
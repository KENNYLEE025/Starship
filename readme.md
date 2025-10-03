Kenny Lee - Starship Readme

ToDo
Add ALL audio files for its respective engine folder(s)
For every m_input, add m_audio
Integrate audio for starship game
Beetle pushdisc other beetles function
Update wave count logic
Set playership fire color
Thrust Backwards - Cannot go back past acceleartion of -20 units per second (?)


Controls - Player Ship - Keyboard
W		- Thrust Forward
A		- Rotate Left
D		- Rotate Right
Space	- Fire Bullet (or print out error if there are more than 100 bullets in the screen)
N		- Spawns new playership if there are more player lives

Controls - Player Ship - Xbox Controller
Thumbstick Left - Orients and thrusts at the direction the thumbstick is pointing (the magnitude of the thumbstick determines the acceleration)
A Button - Fire Bullet (or print out error if there are more than 100 bullets in the screen)

Controls - System - Keyboard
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

Controls - System - Xbox Controller
Start Button - If pressed in game, respawns the player ship if there are more player lives.
			   If pressed in Attraction screen, starts a new game.
A Button - If pressed in attraction screen, starts a new game.

Notes
- You can fire up to 100 bullets at a time before an error pops up
- Debris spawn count is capped at 1000
- GameCommon.hpp is the home of configuration
- Q key is no longer the way to quit the program
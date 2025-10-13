Kenny Lee - Starship Readme

ToDo
Refactor playerRespawn soundID (should only be played, not stored in SoundChannelID)
Fix AABB2 laser box (box is currently an upright square)
	Check if player's physics disc overlaps with AABB2; if true, player takes damage; do nothing for the moth's laser or the moth itself
Randomize velocity and acceleration for enemies and asteroids
Add special gradients to each beetle, wasp, and moth - maybe animate the glowing for some
Integrate sound effects for laser chargeup and firing

Cleanup
- Refactor screen shake to make it modular instead of just the playership death
- Handle IsAlive() ambiguity (Game / Entity)
- - On pause, reduce music volume by 50%, make pause sound effect

If within scope:
	- UI for wave number
	- Add invinciblity to ember moth when at aim state or fire state
	- Add small screenshake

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
K		- Kill all asteroids
N		- When in the Attraction screen, starts a new game
O		- Unpauses the game and advances one frame
P		- Pause/Unpause the game
T		- Slows the game when held down (reduces the game speed to 10% of normal speed)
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


i basis = MakeFromPolarDegrees(zRotationDegrees, uniformScaleXY)
j basis = 90 Deg Rotation
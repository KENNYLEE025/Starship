Kenny Lee - Starship Readme

ToDo
Render stars background (1 layer; the bounding camera box will be dependent on the feature above)
Add gradients to each beetle and wasp
Incrased wave count to ramp up difficulty
 - Increased spawning of enemies
 - Increase health of enemies as waves increase to amp up the difficulty (e.g. 20% multiplicative health percentage increase)
Hit Indications (marked in red for a couple frames every time TakeDamage() is executed unless if the entity is dead)
Entity health bars to track the current health for each entity (except playership as the playership only has 1 health)

New Enemy - Laser Ship (maybe out of scope due to time constraints)
	- Red color, m_health = 5;
	- Only follows player (slower than beetle speed) with no acceleration
	- Upon spawning, the entity will lock at the player's position but will not be able to fire for 2 seconds regardless of what camera they are on.
	- When visible on the game view screen, the entity will start aiming at player for 1s with dark red projectile (50% translucent), then fires for 0.5s (orange with 100% alpha to red with 0% alpha)
	- 2s fire cooldown
	- Upon death, delete any aiming projectile/laser
	- Laser does not collide with other enemies

-= Features =-
Render stars background (1 layer)
Increase health of enemies as waves incrase
Hit Indications
World > Screen (there is an image of my rough draft/pseudocode + visualization of what it would look like)

New Enemy - Laser (Maybe out of scope)
	- Red color, m_health = 5;
	- Only follows player (slower than beetle speed) with no acceleration
	- Starts aiming at player for 1s with dark red projectile (50% translucent), then fires for 0.5s (orange with 100% alpha to red with 0% alpha)
	- 2s Cooldown
	- Upon death, delete any aiming projectile/laser
	- Laser does not collide with other enemies

-= Cleanup =-
Ensure consistency for input update UpdateInputFromKeyboard()
On pause, reduce music volume by 50%, make pause sound effect

-= Starship Platinum =-
UI for wave number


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
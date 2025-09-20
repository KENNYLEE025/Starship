Kenny Lee - Starship Readme


ToDo: 

Saturday
AM
Wasp constantly accelerates towards player
Draw Ring for Wasp
Detect Wasp/Beetle + PlayerShip Collision

PM
Verify Functionality of Lives
Draw Playerships and Green Triangle for Attraction Screen

Sunday
AM 
Draw Playerships and Green Triangle for Attraction Screen (if not finished)
Redo spawning of entities on each wave (make sure they spawn offscreen instead of randomly on the screen)


Controls - Player Ship
E		- Thrust Forward
S		- Rotate Left
F		- Rotate Right
Space	- Fire Bullet (or print out error if there are more than 20 bullets in the screen)

Controls - System
N		- Spawn a new playership if the player was dead
I		- Spawn anew asteroid (or print out error if there are more than 12 asteroids in the screen)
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
Q		- Quits the game
Kenny Lee - Starship Readme

Building Projects:
To run the starship gold game, launch the exe file called Starship_Release_x64.exe.

Controls:
You will have the following controls for the Xbox Controller and for the keyboard

Controls - Player Ship - Keyboard
W		- Thrust Forward; hold this button to keep going forward
A		- Rotate Left; hold this button to keep rotating counterclockwise
D		- Rotate Right; hold this button to keep rotating clockwise
Space	- Fire Bullet; hold this button to keep shooting
N		- When in-game, spawns new playership if there are lives remaining

Controls - System - Keyboard
F1 		- Toggle debug mode 
			Draws a gray line from Player ship to the other entities
			For each entity,
				Draw the cosmetic radius in magenta
				Draw the physics radius in cyan
				Draw the forward vector in red with the length from the center of the entity to the cosmic radius of the entity
				Draw the relative-left vector in green with the length from the center of the entity to the cosmic radius of the entity
				Draw the current velocity vector in yellow
F8		- Hard resets the game (app shuts down, deletes, re-creates, and starts up m_game from scratch)
K		- Kill all entities - Developer debug key
N		- When in the Attraction screen, starts a new game
		
O		- Unpauses the game and advances one frame
P		- Pause/Unpause the game
T		- Slows the game when held down (reduces the game speed to 10% of normal speed)
Space   - When in the Attraction screen, starts a new game
ESC		- If pressed in game, stops the game and goes to the Attraction screen.
		  If pressed in Attraction screen, exits the game and terminates the program. 

Controls	- Player Ship - Xbox Controller
Thumbstick Left - Orients and thrusts at the direction the thumbstick is pointing (the magnitude of the thumbstick determines the acceleration)
A Button		- Fire Bullet (or print out error if there are more than 100 bullets in the screen)

Controls - System - Xbox Controller
Start Button	- If pressed in game, respawns the player ship if there are more player lives.
			      If pressed in Attraction screen, starts a new game.
A Button		- If pressed in attraction screen, starts a new game.

Deep Learning:
After this first project, Starship, and my first experience coding and implementing the 2D engine into the game, I have learned how important it is to organize my code in a way that everyone understands, not just me. My problems throughout the project were how inconsistent my whitespace and naming conventions were when going through my code, followed by the "truism" of how you need to be 100% optimized. The solution to reduce confusion and incrase clarity of my coding was picturing what code is like in terms of an actual language, where a couple code statements without any whitespace would represent a sentence, and a function call is like an equivalent of a paragraph with it's purpose. Yes, optimization is great, but I should always be aware that the readability is much more better if there were a couple smaller lines of code that do the same thing as having one line with long statements. There are many key takeaways that I can utilize for my future programming assignments. 

On top of maintaining readability and consistency, using the debugger frequently (not just hitting the breakpoints but to also set conditions of breakpoints) to pinpoint my runtime issues is cruical when troubleshooting efficiently. This insight was especially from spending valuable time to iterate through a breakpoint to find the array of an entity that was causing issues (such as accesing pointer violations, or an unintentional modification of an array hundreds of indexes in for the debris array). These key takeaways will allow me to be more efficient with how I manage my time with coding: being mindful with edge cases, 

Outside programming, I find it extremely important to draw pictures of each concepts, whether it be overlapping circle checks, or finding an angle between two vectors during lectures. I initially took notes via OneNote but I found it to be hard to retain information really fast, which was why I started bringing my Wacom drawing tablet to take notes. Sure, we have class notes, but for me to write it down instead of just copy and pasting the images, I find that to be much more effective than just relying on the keyboard as I am able to colorcode which forumla goes with what and where each algorithm is used at. It is much more effective that I am able to understand what I write than for someone else to write it down for me as there are times that I may not be able to 100% understand everything from the get-go.

My last takeaway from this is keeping things simple and not overcomplicate things. For instance, during the Embermoth's laser and playership checking, my initial take was doing an Oriented Bounding Box (OBB2) check to see if the laser would overlap with the disc of the playership's physics radius. I thought that it would be a great idea but after discussing this idea with Professor Squirrel, I learned that it would be much more better to just do checks via overlapping circles from the start of the laser to the end of the laser. Sure, it may be slow with how many times I would need to check its overlapping from the start to finish, but the bottom line is that I must be able to implement the features with what I know, and I can change it to something better in the future (for example: TransformVertexArray() function).
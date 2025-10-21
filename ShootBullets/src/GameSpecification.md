

# Player
- For now, represented by a shape defined in the configuration file.
- The player must spawn in the center of the screen at the beginning of the game and after it dies.
- The player moves at a speed read from the configuration file in the following directions:
  - **Up:** `W` key  
  - **Left:** `A` key  
  - **Down:** `S` key  
  - **Right:** `D` key  
- The player is confined to move only within the bounds of the window.
- The player will shoot a bullet toward the mouse pointer when the left mouse button is clicked.  
  The speed, size, and lifespan of the bullets are read from the configuration file.

# Special Ability
- You are free to come up with your own special move, which is fired by the player when the right mouse button is clicked.  
  This special ability must:
  - Spawn multiple entities (bullets, etc.).
  - Have unique graphics associated with them.
  - Introduce a unique game mechanic via a component.
  - Implement a cool-down timer for the special weapon.
- The properties of the special move are **not** in the configuration file.

# Enemy(s)
- Enemies will spawn at a random location on the screen every **X** frames, where **X** is defined in the configuration file.
- Enemies must not overlap the sides of the screen at the time of spawn.
- Enemy shapes have a random number of vertices, between a given min and max number, specified in the configuration file.
- Enemies will be given a random color upon spawning.
- Enemies will be given a random speed upon spawning, within the min and max values specified in the configuration file.
- When an enemy reaches the edge of the window, it should bounce off in the opposite direction at the same speed.
- When **large enemies** collide with a bullet or the player:
  - They are destroyed.
  - **N small enemies** spawn in their place, where **N** is the number of vertices of the original enemy.
  - Each small enemy must have the same number of vertices and color as the original enemy.
  - These small entities travel outward at angles in fixed intervals equal to `(360 / vertices)`.  
	Example: If the original enemy had **6** sides, the **6** smaller enemies will travel outward in intervals of `(360 / 6) = 60` degrees.

# Score
- Each time an enemy spawns, it is given a score component of `N * 100`, where **N** is the number of vertices it has.  
  Small enemies get **double** this value.
- If a player bullet kills an enemy, the game score increases by the score component of the enemy killed.
- The score should be displayed using the font specified in the configuration file, positioned in the **top-left corner** of the screen.

# Drawing
- In the render system, all entities should have a slow rotation to make the game visually appealing.
- Any entity with a **lifespan** that is still alive should have its color **alpha channel** adjusted based on its remaining lifespan.
  - Exllample: If an entity has an **80-frame lifespan** and **25 frames remaining**,  
	its alpha value should be set to `(float) 25 / 80 * 255`.  
  - The alpha sh ould start at `255` when first spawned and gradually decrease to `0` on its last frame.

# GUI
You must construct a **GUI using ImGui** with the following functionalities:
- The GUI must display options to **turn off each system independently**.
- For each entity in the game, the GUI must list:
  - **ID**
  - **Tag**
  - **Position**
- You must display a list of all entities, as well as categorized lists by entity tags.
- The GUI must allow **destroying** a selected entity via UI interaction.
- You must be able to **change the enemy spawn interval** through the GUI.
- You must be able to **manually spawn enemies** through the GUI.
- The GUI must be **usable** and **clearly presented**.

# Misc
- The **`P` key** should **pause** the game.
- The **`ESC` key** should **close** the game.

---

# Configuration File
The configuration file will contain **one line per setting**, specifying:
- **Window size**
- **Font format**
- **Player, bullet, and enemy specifications**


### **File Format**

	Window W H FL FS
	- This line declares that the SFML Window must be constructed with width W and the height H, each of which will be integers. FL is the frame limit that the
	  window should be set to, and FS will be an integer which specifies whether to display the application in full-screen mode (1) or not (0)

	Font F S R G B
	- This lines defines the font which is to be used to draw text for this program. The format of the line is as follows:
	Font File       F        std::string(it will have no spaces)
	Font Size       S        int
	RGB Color       (R,G,B)  int , int , int

	Player Specification:
	Player SR CR S OT FR FG FB OR OG OB V
	   Shape Radius          SR         float
	   Collision Radius      CR         float
	   Speed                 S          float
	   Fill Color            FR,FG,FB   int, int, int
	   Outline Color         OR,OG,OB   int, int, int
	   Outline Thickness     OT         float
	   Shape Vertices        V          int
	   
	Enemy Specification:
	Enemy SR CR SMIN SMAX VEMIN VEMAX OR OG OB OT VMIN VMAX L SI
	   Shape Radius          SR         float
	   Collision Radius      CR         float
	   Min / Max Speed       SMIN,SMAX  float, float
	   Min / Max velocity       VEMIN,VEMAX  flo=at, float
	   Outline Color         OR,OG,OB   int, int, int
	   Min / Max vertices    VMIN,VMAX	int
	   Small Lifespan        L          int
	   Spawn Interval        SI         int


	Bullet Specification:
	Bullet SR CR S OT FR FG FB OR OG OB  V L CF
	   Shape Radius          SR         float
	   Collision Radius      CR         float
	   Speed                 S          float
	   Fill Color            FR,FG,FB   int, int, int
	   Outline Color         OR,OG,OB   int, int, int
	   Outline Thickness     OT         float
	   Shape Vertices        V          int
	   Lifespan              L          int
	   Cooldown Frame        CT         int




Assignment Hints:

the professor recommends approaching this assignment in the following order:

	1. Save Configuration file reading until later, after entities implemented
	2. Implement the basic functionality in the EntityManager class
	   Implement the EntityManager addEntity() and update() so you can start testing the Game class quickly. Dont worry about the update()
	   function which deletes the dead entities until later when you get more game mechanics working.
	3. Implement basic of the Game class:
		a. Construct a player Entity using the spawnPlayer() function
		b. Implement basic drawing of entities using the Game::sRender() function
		c. Construct some enemies using the spawnEnemy() function
		d. Construct a bullet using the spawnBullet() function
	4. Implement Player Movement in Game::sUserInput and Game::sMovement
	5. Implement the EntityManager::update() function so it deletes dead entities
	6. Implement the EntityManager::getEntities(tag) functionality
	7. Implement Collisions in sCollision and entity destroy() if its dead
		

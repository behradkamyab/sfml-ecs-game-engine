


Assets:
	- Entities in this game will be rendered using various textures and animations
		which we will be calling with assets ( Along the font )
	- Assets will be load once at the start of the program and it will be held in Assets
		class which is stored in GameEngine class
	- All assets are defined in Assets.txt which the syntax will be shown below

Notes:
	- ALl entities positions denote at the center of their rectangular sprite
	  it also denotes the center of the bounding box,if it has one this is set 
	  via sprite.SetOrigin() in the animation class ctor


Player:
	- the player entity in the game is represented by --- which has several different animations like:
	  Stand, Run, Air and must determine which state the plater currently in and assign the correct animation
	- the player move with these following controls:
	  Left: A , Right: D , Jump: W , Shoot: Space
	- the player can left/right jump and shoot any time in this game, it means it can move left/right
	  while he is in the air
	- if the jump key continuously held it should not continuously jump,but it should only once per press button
		if player lets go of the jump key in mid-air it should start falling back down immediately.
	- if player moves left/right , the player sprite will face in that direction until the other direction
		has pressed.
	- bullets shot by the player travels in the direction the player is facing
	- the player collides with 'Tiles' entities in the level (see the level syntax) and cannot move through them.
		the player lands on tile entity and stands in place if it falls on it from above
	- the player will not collide with 'dec' (Decoration) entities in the level.
	- if the player falls below of bottom of the screen, they respawn at the start
	- player should have gravity component which constantly accelerate it downward on the screen until it colides
	  with a tile
	-  the player has a maximum speed which is specified in the level file which it should not exceed in either 
	  X and Y direction
	- the player will be given a CBoundingBox of a sized specified in the level file
	- the players sprite bounding box are centered on players position

Animation:
	- see below for animation assets specification
	- animations are created with storing multiple frames inside the texture
	- animation class handle frame advancement based on animation speed
	- you need to implement animation::Update() to properly progress animations
	- you need to implement animation::has_ended() which returns true if an animation
	  has finished its last frame, false otherwise.
	- animations can be repeating (loop forever) or non-repeating
	  (play once)
	- any entity with a non-repeating animation should be destroyed once its animation has_ended()
	  returns true (has finished one cycle)


Decoration entity:
	- decoration entities ('Dec' in a level file) are simply drawn to the screen and do not
	  interact with any other entities in the game in any way
	- decoration can be given any animation in the game, but intuitively they should be reserved for things like clouds, bushes etc
	


Tiles:
	- Tiles are entities that define the level geometry and interact with players
	- Tiles can be given any animation that is defined in the assets file
	- Tiles will be given a CBoundingBox equal to the size of the animation
	  m_component_manager<CAnimation>(tile.get_id()).animation.get_name()
	- tiles have different behavior on which animation they are given


Brick Tiles:
	- Brick Tiles are given 'Brick' animation box
	- when a brick tile collides with a bullet or is hit by a player from below:
		-its animation should change to 'Explosion' (non-repeated)
		-non-repeating animation entities are destroyed when has_ended() is true
		_its CBoundingBox component should be removed
		
Question Tiles:
	- question tiles are given the 'Question' animation when created
	- When a Question tile is hit by a player from below, 2 things happen:
		- its animation changes to the darker 'Question2' animation
		- a temporary lifespan entity with the 'Coin' animation should apear
		  for 30 frames, 64 pixels above the location of the Question entity


GUI:
	- you must construct a gui using ImGui has the following functionality:
	- GUI must display options to turn off each systems independetly
	- for each entity in the game, the GUI must list the ID, tag and position
	  of that entity. You must display a list of all entities, as well as
	  lists of entities by their tag. you must also have some way of destroying a
	  given entity by interacting with the UI element associated with it
	  (this is essentially the same as AZ, to help u in debugging game)

Rendering:
	- entities are rendered in the order that they are stored in the m_entity_manager_,
	 _



Bonus:
	- any special effects which do not alter game play can be added up to it
	- you may develop a 'special weapon' that has special effects


Misc:
	- the 'P' keys should pause the game
	- pressing 'T' key toggles drawing textures
	- presing the 'C' key toggles drawing bounding boxes of entities
	- pressing 'G' key toggles drawing of the grid
		ths should very helpful for debugging
	the 'ESC' key should go 'Back' to main menu, or quit if on the main menu

-------------------------------------------------------------------------------------
Config files:
	- there will be two configuration files in this game. the assets config file, and the level config file
-------------------------------------------------------------------------------------


Asset file specification:

there will be three different line types in the assets file, each of which correspond to a different type of asset. they are as follows:

Texture Asset Specification:

Texture N P
	Texture Name		n		std::String (it will have no space)
	Texture FilePath	p		std::String (it will have no space)
		
	
Animation Asset Specification:

Animation N T F S
	Animation Name		N		std::String (it will have no space)
	Texture Name		T		std::String (refers to an existing texture)
	Frame Count			F		int (Number of frames in the animation)
	Anim Speed			S		int (Number of game frames between anim frame)


Font Asset Specification:

Font N P
	Font Name		N		std::String (it will have no space)
	Font FilePath   P		std::String (it will have no space)



-------------------------------------------------------------------------------------



Level Specification:

Game levels will be specified by a level file, which will contain a list of entity specifications,
one per line. it will also contain a single line which specified properties of the player in that level. in this way,
you can define an entire level in the data file, rather than in programming code. the syntax of the lines of the level
files are as follows.

Important note:
	All (GX,GY) positions given in the level specification file are given in 'grid' coordinates. the 'grid' cells
	are of size 64 by 64 pixels. and the entity should be positioned such that the bottom left conrner of its tetxture
	is aligned with the bottom left corner of the given grid coordinate. the grid starts at (0 , 0) in the bottom-left
	of the screem and can be seen by pressing the G key while the game is running




Tile Entity Specification:
Tile N GX GY
	Animation Name	N	std::string (Animation asset name for this title)
	GX Grid X pos	GX	float
	GY Grid Y pos	GY	float


Decoration Entity Specification:
Dec	N GX GY
	Animation Name	N	std::string (Animation asset name for this title)
	Position		X	float
	Position		Y	float

Player Entity Specification:
Player	X Y CX CY	S Max J GY B
	Grid pos					X Y	float float (starting position of the player)
	Bounding box Width/Height	CX CY	float float
	Left/Right speed			S		float
	max speed					Max		float
	jump speed					J		float
	Gravity						GY		float
	Bullet Aniamtion			B		std::string (animation asset to use for bullets)



------------------------------------------------------------------------------------

Assignment hints:
	

Rendering System:
- First implement the rendering system

- implement Animation::update() and has_ended() any time you want
- implement ScenePlay::load_level()

	after created the rendering system, once you correctly read in the different types of entities
	add them to the entity manager and they should automatically be drawn to screen. add the correct 
	bounding boxes to Tile entities, and no bounding boxes to dec entities.
	
	As part of this step, implement ScenePlay::grid_to_mid_pixel() func which takes in as parameters a
	grid x,y position and an entity,and return the vector2f position of the center of that entity. you must
	use the animation size of the entity to determine where its center points should be. this means you should
	first implemented the CAnimation component first so that it can be use to calculate the mid point in this func

- Implement ScenePlay::spawn_player()
	read the config of player in the level file. this is where the player should be positioned after he died


- Implement some simple WASD u/l/d/r movement for the player so that you can use this for test collision for future
	You must use register_action() to register a new action for the scene.and then implement s_do_action()

- Implement ScenePlay::spawn_bullet()
	bullet should shoot when the space is pressed and it should in the same direction as where the face player is
	holding down the space should not shoot the bullet continuously. A new bullet can only when be shoot when the space
	key released. use the entity CInput.can_shoot variable to implement this

- Implement Physics::get_overlap()
	this func should return the overlap dimensions between the bounding boxes of 2 entities. get_previous_overlap()
	should be a copy/paste of this solution except using the prev position positions instead of the current positions of entity
    if either input entity has no bounding box, then return vector2f(0 , 0)


- Implement Collision resolution such that when the player collides with a non-decorative tile, the player cannot
	enter it overlap it when the player collides with a tile from below, its y-velocty should be set to zero so that it
	falls back downward and doesnt hover below the title


- Implement a way of detecting which side the player collided with the tile


- Change the controls such that they are the proper left/right/jump
	NOTE: all movement logic should be in the movevment system the s_do_action() system is ONLY used to set the proper
	CInput variable.


- Implement gravity such that the player falls toward the bottom of the screen and lands on tiles when it collides with a tile
	from above you should set its vertical speed to zero that gravity does not continue to accelerate the player downward
	


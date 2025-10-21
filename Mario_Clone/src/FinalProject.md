

Must be implemented using ECS and ImGui/SFML


Game Type Suggestion =>
1- platformer (MegaMan - Celeste - Mario)
2- Top-Down Shooter (Hotline miami)
3- 2D RPG (Zelda - Pokemon , diablo)

must contain at least 3 pre-built levels and one final boss battle level

must contain a custom menu that allows the player to play the game edit levels or select options
must contain a sort of in-game menu (item selection - inventory - options)
must contain a level editor that allows for loading editing and saving levels
must contain a GameOver screen indicating the game has ended
all levels , players and configurations must be set in a configuration file external


Game Scenes 

- Main Menu that implements the main menu of the game and options
- overworld map scene that allows for level selection / game progression (super mario world)
- main game play scene that implements the game physics of the main gameplay mode
- some sort of in-game inventory system that allows the player to select items and use them
- level editor scene that implements edit level functionality
- game over scene that implements some sort of animations and the credits



Required gameplays and mechanics

collisions:
	- Rectangular bounding box collisions between some entities
	- some collision between player and level geometry (walls , tiles etc)
Movement:
	- must contain at least 2 movement abilities with cooldown and resource cost
	- game movements ability:
		- double jump
		- dash (with invulnerability)
		- wall jump
		- jetpack with fuel
Bullets/ Weapon:
	- at least 3 different weapons to use
	- some weapon ideas
		- boomrang (return when thrown)
		- shotgun several bullets fired
		- Sword melee weapon
		- grenade (explosive)
	- weapons must be swappable during gameplay via hotkeys or ui
	- at least one weapon must consume ammo that is obtainble during game play
	note: weapons should not to be standat KILL weapon you could have a bomb for example to make laugh everyone till
	they die
NPCs
   - at least 3 different NPCs non-player characters act as enemy  or allies
   - must contain basic AI like path-finding / shooting / patroling / battling with the player
   -  each npc has unique weapon to interact with the player
	
Hit Points / Damage:
   - player / enemies must have hit points (life) and take damage (die)
   - Invincibility frames after taking damage
   - Enemy HP levels must be displayed to user in some way

Objects / Inventory
	- at least 3 different items should be obtainable during gameplay
	- UI should display inventory of these items allow for their use to obtain
	- like => health packs regain HP - Sprint portion - Teleport scroll

Ray casting for visibility
	- ray casting calculations should be used to determine visibility of objects
	   - examples => turret fires when player enters the sight
	   - npc aggros when player enters the sight

Gravity / Acceleration
	- there must be some gravity / attractor in the game that applies acceleration to player

Camera/World view
	- your game must has at least 2 different camera views
	- main camera view ecample => 
	   - standard main camera view of player
	   - mini - map local camera view that shows player position

Audio
    - background music during game play / menu scenes
	- sound effects that occurs for such events like hit item pickup ui selection etx

Assets:
    

Required Gameplay mechanics that is not in the videos

Options:
    - you must have an options menu that allows the player to change the game settings :
	   - volume
	   - sound effects
	   - Gameplay difficulty (Normal Easy Hard) (easy -> deal 2x , take 0.5x damage) (hard -> deal 0.5x, take 2x damage)
	   - rebind main gameplay keys (right left up down)

Game Progression
	- overworld map should somehow lock or unlock game progression based on levels completed
	- the ability to save / load the levels to a file

Status Effect
   - at least 2 different status effects should be implemented
   - status effects are obtainable in some way (item collision ability etc) which alter the gameplay for a limited of amount time
	- games status effects like => speed potion - Quad damage - Invincibility star

User Interface / HUD
   - must have a hud that displays the following information:
	- player health 
	- weapons and ammos
	- Game progression
	- status effects / timer
	- other UI elements listed here 
	Note should not use ImGui and must be implemented by myself

Moving Tiles
    - must include some part of the level that has moving tiles like platformers or elavators

Shaders
    - at least 3 different shaders should be used in the game to alter entity appearance in a meaningful way
	- some shaders examples =>
	 - entity turn gray scale when frozen
	 - glowing green outline for radiation
	 - Altering colors like super mario

Parallax
   - must incorporate some sort of parallax effect via multiple backgrounds layers in some way
   - parallax example =>
	- background layers to indicate depth
	
Ray casting for simple lightning effects
   - some lightning effects =>
	- torch illumination around the player
	- flashlight sends light in a cone

Path-Finding / Steering
   - some entities in game must exhibit non-trivial path-finding or smooth-steering behavior
   - some examples =>
	- heat seeking missiles smooth steers towards target entity
	- path finding algorithm used to guide npc toward player

Extras
   - really complicated lightning effects full room with shadows
   - currency system that allows you to buy items
   - fancy NPC AI
   - Particle system
   - dialog system that allows you to talk to npcs
   - experience / leveling system
	
	- 
Level Editor:
   - the game must contain some sort of level editor like megaManMaker
	- All of your gameplay levels must be able to be made from within the level editor.overworld map can be hard coded
	- this level editor must operate on a grid 
	- level editor must be made mostly in ImGui

Level Editor functionality
   - menu that allows you to select an existing level to edit
	- ability to select and place any texture / Animation defined in the assets file into the level
	- any parameters of specific entities must be editable via the level editor for example:
	  - whether npc block vision , movement or neither
	  - the hit points / damage  of npcs in level
	- the patrol points of moving tiles  or npcs

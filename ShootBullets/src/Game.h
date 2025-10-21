#pragma once

#include <random>

#include "Managers/ComponentManager.h"
#include "Managers/EntityManager.h"
#include "Managers/StateManager.h"
#include "Managers/TextureManager.h"

static float random_float(float min, float max)
{
	static std::random_device rd;  // Seed generator
	static std::mt19937 gen(rd()); // Mersenne Twister engine
	std::uniform_real_distribution<float> dist(min, max);
	return dist(gen);
}

static int random_int(int min, int max)
{
	static std::random_device rd;   // Seed generator (hardware-based)
	static std::mt19937 gen(rd());  // Mersenne Twister engine
	std::uniform_int_distribution<int> dist(min, max); 
	return dist(gen);
}


enum class SYSTEM {MOVEMENT, COLLISION , ENEMYSPAWNER , LIFESPAN , COUNT};


struct GameConfig	{ unsigned W, H, FL, FS; };
struct FontConfig	{ int   F, S, R, G, B; };
struct PlayerConfig { float SR, CR, S, OT; int FR, FG, FB, OR, OG, OB , V; };
struct EnemyConfig	{ float SR, CR, SMIN, SMAX, VEMIN , VEMAX, OT; int OR, OG, OB, VMIN, VMAX, L, SI; };
struct BulletConfig { float   SR, CR, S, OT ; int FR, FG, FB, OR, OG, OB, V, L, CF; };

class Game
{
private:
	//Window variables

	
	std::unique_ptr<sf::RenderWindow>		 m_window_;					// window of our game
	//Resources
	sf::Font								 m_font_;					// the font we will use to draw
	sf::Text								 m_text_;					// the score text to be drawn to screen
	// Managers
	StateManager*							 m_state_manager_;			// state manager for managing the state
	TextureManager*							 m_texture_manager_;		// textures manager
	EntityManager*							 m_entity_manager_;			// Vector of entities to maintain 
	ComponentManager*						 m_component_manager_;	
	//Configs
	GameConfig								 m_game_config_;
	FontConfig								 m_font_config_;
	PlayerConfig							 m_player_config_;
	EnemyConfig								 m_enemy_config_;
	BulletConfig							 m_bullet_config_;
	sf::Clock								 m_delta_clock_;
	int										 m_score_ = 0;
	int										 m_current_frame_ = 0;
	int										 m_last_enemy_spawn_ = 0;
	int										 m_last_shoot_ = 0;
	bool									 m_paused_  = false;			// whether we update the game logic
	bool									 m_running_ = true;				// whether the game is running
	std::array<bool , (size_t)SYSTEM::COUNT> m_systems_active_{ true, true, true, true };		// used in imgui checkboxes for turn off / on systems

	
	void init(const std::string& config_path);						// initialize the GameState with config file
	void parse_config(const std::string& config_path);				// Parse the config to their struct from config file
	void set_paused(bool paused);									// pause the game


	void s_movement();												// System: Entity Position / Movement update
	void s_user_input();											// System: User Input
	void s_life_span();												// System: Lifespan
	void s_render();												// System: Render / Drawing
	void s_gui();													
	void s_enemy_spawner();											// System: Spawn Enemies
	void s_collision();												// System: Collisions


	void spawn_player();
	void spawn_enemy();
	void spawn_small_enemies(std::shared_ptr<Entity> enemy);
	void spawn_bullets(const std::shared_ptr<Entity>& player, const sf::Vector2f& target);
	void spawn_special_weapon(const std::shared_ptr<Entity>& player);



	std::shared_ptr<Entity> player();
	// helper functions to clean the code
	void player_s_movement();
	void player_s_collision();
	void player_window_collision();
	void player_enemy_collision();
	void player_small_enemy_collision();


	void enemy_s_movement();
	void small_enemy_s_movement();
	void small_enemy_s_life_span();
	void enemy_s_collision();
	void enemy_window_collision();


	void bullet_s_movement();
	void bullet_s_life_span();
	void bullet_enemy_s_collision();
	void bullet_small_enemy_s_collision();


	void draw_grid();
public:
	Game(const std::string & config_file, StateManager* state_manager , TextureManager* texture_manager , EntityManager* entity_manager , ComponentManager* component_manager);
	~Game();


	
	void run();
};


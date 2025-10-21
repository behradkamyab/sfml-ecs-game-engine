#pragma once

#include <unordered_map>
#include <SFML/Window/Window.hpp>

#include "Action.hpp"
#include "Managers/AssetManager.h"
#include "Managers/EntityManager.h"

class Action;
class Scene;


struct GameConfig { unsigned W, H, FL, FS; };

class GameEngine
{
private:
	std::unique_ptr<sf::RenderWindow>							m_window_;				// window of our game
	std::unordered_map<std::string ,std::shared_ptr<Scene>>	    m_scenes_;				// All of our scenes (like states)
	GameConfig													m_game_config_;
	std::unique_ptr<AssetManager>								m_assets_;
	std::string													m_current_scene_;
	bool														m_running_ = true;
	sf::Clock												    m_clock_;			



	
	void init_scenes();
	void parse_config(const std::string& config_path);

	std::shared_ptr<Scene>& current_scene();

	bool is_running() const;
	void handle_key_event(sf::Keyboard::Scan scan, Action::Type type);
public:
	GameEngine(const std::string& config_path );
	
	~GameEngine() = default;

	void initialize(const std::string& assets_path);

	void update(const float dt);
	void run();


	void quit();
	void change_scene(const std::string& scene_name);
	void s_user_input();
	void s_render();
	std::unique_ptr<AssetManager>& get_assets();
	std::unique_ptr<sf::RenderWindow>& window();
	
};







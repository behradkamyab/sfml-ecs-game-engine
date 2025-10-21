#pragma once
#include <string>
#include <unordered_map>
#include <SFML/Window/Keyboard.hpp>

#include "../Action.hpp"
#include "../Managers/ComponentManager.h"


/// <summary>
/// the scene base class store the action map and o register (map) key to an action we create
/// a function register_action(int,int) which will insert the action name enum into the map
/// each scene will have its own map so we can have different action available
/// </summary>

class Action;
class GameEngine;
class EntityManager;



class Scene
{
protected:
	GameEngine*												m_game_;
	std::unique_ptr<EntityManager>							m_entity_manager_;
	std::unique_ptr<ComponentManager>						m_component_manager_;
	int														m_frame_ = 0;
	std::unordered_map<sf::Keyboard::Scan, Action::Name>	m_action_map_;
	bool													m_paused_ = false;
	bool													m_has_ended_ = false;



public:
	virtual ~Scene() = default;

	void virtual update(const float dt) = 0;								// each scene has its update function
	void virtual s_do_action(const Action & action) = 0;			// each scene has its own do action system
	void virtual s_render() = 0;							//each scene has its own render system

	void simulate(float dt,int a)
	{
		if (!m_paused_)
		{
			update(dt);
			
		}
		m_frame_++;
	}
	void do_action(const Action& action)
	{
		// wrap the s_do_action inside the do_action and call the do_action outside because maybe later before we want to handle the action we want to log or validate like

		// Validate (action)
		// Log (action)
		s_do_action(action);
	}
	void register_action(sf::Keyboard::Scan input_key , Action::Name action_name)
	{
		m_action_map_[input_key] = action_name;
	}


	const std::unordered_map<sf::Keyboard::Scan, Action::Name>& get_action_map() const { return m_action_map_; }

	Scene() = default;
	Scene(GameEngine* game_engine):
	m_game_(game_engine){}
	
};

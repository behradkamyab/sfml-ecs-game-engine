#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/Window.hpp>
#include<SFML/System.hpp>

#include<vector>
#include<iostream>
#include<fstream>
#include<sstream>
#include<stack>
#include<map>

#include "../Managers/TextureManager.h"


class ComponentManager;
class ComponentsManager;
class EntityManager;
class StateManager;

class State
{
private:


protected:
	sf::RenderWindow* m_window_; // a pointer to the window in the game object
	std::map<std::string, int>* m_supported_keys_; // a pointer to the supported keys map that game can supported
	std::map<std::string, int> m_key_binds_; // the map that can each state has to map the supported keys to the specific state keys
	StateManager* m_state_manager_; // a pointer to the state manager so each state can keep track of other states
	TextureManager* m_texture_manager_;//a pointer to the textures manager in game.h


	bool m_quit_ = false;


	sf::Vector2i m_mouse_pos_screen_;
	sf::Vector2i m_mouse_pos_window_;
	sf::Vector2f m_mouse_pos_view_; // we use this one to click or AKA view 




	EntityManager* m_entity_manager_;
	ComponentManager* m_component_manager_;

	// functions

	virtual void bind_keys() = 0; // bind the supported keys to their appropriate key-bind
	virtual  sf::Texture* get_texture(const TEXTURE_ID texture_id); // get a reference to the specific texture
public:
	State(sf::RenderWindow* window, std::map<std::string, int>* supported_keys, StateManager* state_manager, TextureManager* texture_manager 
		  ,EntityManager* entity_manager, ComponentManager* component_manager);
	virtual ~State() = default;

	// getters

	const bool& get_quit() const; // return the quit variable flag


	// Funcs

	virtual void end_state() = 0;

	virtual void update_mouse_positions();
	virtual void update_input(const float& dt) = 0;
	virtual void update(const float& dt) = 0;
	virtual void render(sf::RenderTarget* target = nullptr) = 0;

};


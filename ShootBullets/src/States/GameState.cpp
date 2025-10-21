#include "GameState.h"

#include "../Components/CSprite.hpp"
#include "../Managers/ComponentManager.h"
#include "../Managers/EntityManager.h"


/// <summary>
/// GameState class represents a specific state of the game where all game-related functions are executed.
/// It inherits from the State base class and implements its virtual functions.
/// </summary>

void GameState::bind_keys()
{
	/*
			@return void
			bind the supported keys that has been loaded from game and bind them to the key binds variable
	*/
	m_key_binds_["MOVE_LEFT"] = m_supported_keys_->at("A");
	m_key_binds_["MOVE_UP"] = m_supported_keys_->at("W");
	m_key_binds_["MOVE_RIGHT"] = m_supported_keys_->at("D");
	m_key_binds_["MOVE_DOWN"] = m_supported_keys_->at("S");
	m_key_binds_["ESCAPE"] = m_supported_keys_->at("Escape");

	//Todo put these to its own config file and create input stream to read it
}

void GameState::init_bind_keys()
{

	/*
			@return void
			call the bind keys function in the ctor of game state
	*/
	bind_keys();
}

GameState::GameState(sf::RenderWindow* window, std::map<std::string, int>* supported_keys, StateManager* state_manager, TextureManager* texture_manager, EntityManager* entity_manager, ComponentManager* component_manager)
	:State(window, supported_keys, state_manager, texture_manager ,entity_manager ,component_manager)
{
	init_bind_keys();
	
}

//void GameState::check_for_quit()
//{
//
//	/*
//			@return void
//			check for the quit flag in every frame to check if it is true or false
//	*/
//	State::check_for_quit();
//}

void GameState::end_state()
{
	/*
			@return void
			the function will be called and all the  things that should happen before closing state will happen like saving game and etc and then turn the flag to true
	*/
	m_quit_ = true;
}

void GameState::update_player()
{
	

}

void GameState::update_input(const float& dt)
{
	/*
			@return void
			update the key events each frame
	*/
	if (sf::Keyboard::isKeyPressed(static_cast< sf::Keyboard::Key >( m_key_binds_.at("ESCAPE") )))
		end_state();

}


void GameState::update(const float& dt)
{
	/*
			@return void
			update the game state in each frame
	*/
	update_mouse_positions();
	update_input(dt);
}

void GameState::render(sf::RenderTarget* target)
{
	///*
	//		@return void
	//		draw the game objects to the specified target
	//	*/
	//if (target == nullptr)
	//	target = m_window_;
	//// Todo remove too

	//
	//auto player_entities = m_entity_manager_->get_entities("Player");
	//if (!player_entities.empty())
	//{
	//	size_t player_id = player_entities.back()->get_id();
	//	auto sprite = m_component_manager_->get_component<CSprite>(player_id);

	//	if (sprite)  // Check if the component exists
	//		target->draw(sprite->get_sprite());
	//	else
	//		std::cerr << "CSprite not found for entity " << player_id << std::endl;
	//}
}

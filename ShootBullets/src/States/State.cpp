
#include "State.h"

#include "../Managers/StateManager.h"

sf::Texture* State::get_texture(const TEXTURE_ID texture_id)
{
	return m_texture_manager_->get_texture(texture_id);
}

State::State(sf::RenderWindow* window, std::map<std::string, int>* supported_keys, StateManager* state_manager, TextureManager* texture_manager
			 , EntityManager* entity_manager, ComponentManager* component_manager):
m_entity_manager_(entity_manager),
m_component_manager_(component_manager)

{
	m_window_ = window;
	m_supported_keys_ = supported_keys;
	m_state_manager_ = state_manager;
	m_texture_manager_ = texture_manager;

}

const bool& State::get_quit() const
{
	/*
			@return bool
			return the quit bool variable
	*/
	return m_quit_;



}



void
State::update_mouse_positions()
{
	/*
			@return void
			update the 3 mouse positions in each frame
	 */
	m_mouse_pos_screen_ = sf::Mouse::getPosition();
	m_mouse_pos_window_ = sf::Mouse::getPosition(*m_window_);
	m_mouse_pos_view_ = m_window_->mapPixelToCoords(sf::Mouse::getPosition(*m_window_));
}

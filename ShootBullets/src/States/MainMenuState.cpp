
#include "MainMenuState.h"

#include "GameState.h"
#include "../Entity/Entity.hpp"


class Entity;

void MainMenuState::init_fonts()
{
	/*
			@return void
			Initialize the font of the main menu state
	*/
	if (!m_font_.openFromFile("../Assets/secretmemories.ttf"))
	{
		std::cout << "The font couldn't loaded" << std::endl;
	}



}

void MainMenuState::bind_keys()
{
	/*
			@return void
			bind the supported keys to the appropriated keys in the state
	*/

	std::ifstream i_stream("../Configs/MainMenu_KeyBinds.ini");
	if (i_stream.is_open())
	{
		std::string key1 = "";
		std::string key2 = "";
		while (i_stream >> key1 >> key2)
		{
			m_key_binds_[key1] = m_supported_keys_->at(key2);
		}
	}
	i_stream.close();
}

void MainMenuState::init_bind_keys()
{
	/*
			@return void
			call the bind key function in the ctor
	*/
	bind_keys();
}

void MainMenuState::init_texture()
{
	/*
			@return void
			Initialize the texture of the main menu state
	*/
	m_background_texture_ = get_texture(TEXTURE_ID::BACKGROUND);
	m_background_texture_->setSmooth(true);
	m_background_.setTextureRect(sf::IntRect({ 0 , 0 }, { 1152 , 864 }));
	m_background_.setTexture(m_background_texture_);
}




MainMenuState::MainMenuState(sf::RenderWindow* window, std::map<std::string, int>* supported_keys, StateManager* state_manager, TextureManager* texture_manager, EntityManager* entity_manager, ComponentManager* component_manager) :
	State(window, supported_keys, state_manager, texture_manager, entity_manager, component_manager),
	m_buttons_{
			 Button(( m_window_->getSize().x - 200.f ) / 2.f ,300.f, 200.f, 100.f, &m_font_, "Resume", sf::Color({70,70,70,200}),
					sf::Color({150,150,150,255}), sf::Color({20,20,20,200})),
			 Button(( m_window_->getSize().x - 200.f ) / 2.f , 430.f, 200.f, 100.f, &m_font_, "New Game", sf::Color({70,70,70,200}),
					sf::Color({150,150,150,255}), sf::Color({20,20,20,200})),
			 Button(( m_window_->getSize().x - 200.f ) / 2.f , 560.f, 200.f, 100.f, &m_font_, "Load Game", sf::Color({70,70,70,200}),
					sf::Color({150,150,150,255}), sf::Color({20,20,20,200})),
			 Button(( m_window_->getSize().x - 200.f ) / 2.f , 690.f, 200.f, 100.f, &m_font_, "Settings", sf::Color({70,70,70,200}),
					sf::Color({150,150,150,255}), sf::Color({20,20,20,200})),
			 Button(( m_window_->getSize().x - 200.f ) / 2.f , 820.f, 200.f, 100.f, &m_font_, "Quit", sf::Color({70,70,70,200}),
					sf::Color({150,150,150,255}), sf::Color({20,20,20,200}))
	}
{
	m_background_.setSize(sf::Vector2f(static_cast< float >( m_window_->getSize().x ), static_cast< float >( m_window_->getSize().y )));
	init_fonts();
	init_bind_keys();
	init_texture();

}

//void MainMenuState::check_for_quit()
//{
//	State::check_for_quit();
//}

void MainMenuState::end_state()
{
	/*
			@return void
			this function will be called and after cleanup turn the flag true
	*/
	m_quit_ = true;
}

void MainMenuState::update_input(const float& dt)
{
	/*
			@return void
			update the input events in each frame and also check for the quit flag from the base class
	*/

}

void MainMenuState::update_buttons(const float& dt)
{
	/*
			@return void
			update all the buttons in this state and check if the quit button is pressed or not and if it is pressed, it will be quit
	*/
	for (auto& i : m_buttons_)
	{
		i.update(m_mouse_pos_view_);
	}

	// Start new game

	if (m_buttons_[1].is_pressed())
	{
		m_state_manager_->push_state(std::make_unique<GameState>(m_window_, m_supported_keys_, m_state_manager_, m_texture_manager_, m_entity_manager_, m_component_manager_));
	}

	// Quit the game
	if (m_buttons_[4].is_pressed()) // for efficiency use std::array and the last one is for quitting 
	{
		end_state();
	}
}

void MainMenuState::update(const float& dt)
{
	/*
			@return void
			update the main menu state
	*/
	update_mouse_positions();
	update_input(dt);
	update_buttons(dt);

}
void MainMenuState::render_buttons(sf::RenderTarget* target)
{
	/*
			@return void
			render all the buttons to the window
	*/
	for (auto& i : m_buttons_)
	{
		i.render(target);
	}
}

void MainMenuState::render(sf::RenderTarget* target)
{
	/*
			@return void
			render the main menu state
	*/
	if (target == nullptr)
		target = m_window_;

	target->draw(m_background_);
	render_buttons(target);
}

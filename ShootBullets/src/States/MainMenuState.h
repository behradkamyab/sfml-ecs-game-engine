#pragma once


#include "../Managers/StateManager.h"
#include "../Resources/Button.h"

class Entity;

class MainMenuState :
	public State
{

private:
	sf::RectangleShape m_background_; // the background of main menu state
	sf::String m_title_; // title of main menu state
	sf::Font m_font_; // font
	std::array<Button, 5> m_buttons_; // fixed-sized array of all the main menu states buttons
	sf::Texture* m_background_texture_; // a pointer to the background texture


	void bind_keys() override;
	void init_fonts();
	void init_bind_keys();
	void init_texture();

public:
	MainMenuState(sf::RenderWindow* window, std::map<std::string, int>* supported_keys, StateManager* state_manager, TextureManager* texture_manager, EntityManager* entity_manager, ComponentManager* component_manager);



	void end_state() override;
	void update_input(const float& dt) override;
	void update_buttons(const float& dt);
	void update(const float& dt) override;

	void render_buttons(sf::RenderTarget* target);
	void render(sf::RenderTarget* target) override;
};


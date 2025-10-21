#pragma once
#include <SFML/Graphics.hpp>


enum button_states
{
	BTN_IDLE = 0,
	BTN_HOVER,
	BTN_ACTIVE
};

class Button
{
private:
	short unsigned int m_button_state_;

	sf::RectangleShape m_shape_; // the rectangle of the button the main shape
	sf::Font* m_font_; // the font of the button
	sf::Text m_text_; // the title of the button



	sf::Color m_idle_color_; // 3 different colors
	sf::Color m_hover_color_;
	sf::Color m_active_color_;

	void update_button(short unsigned int button_state);

public:
	Button(float x, float y, float width, float height,
		   sf::Font* font,
		   std::string title,
		   sf::Color idleColor,
		   sf::Color hoverColor,
		   sf::Color activeColor);
	~Button();

	// Accessors
	bool is_pressed() const;



	// Functions
	void update(const sf::Vector2f mouse_pos);
	void render(sf::RenderTarget* target);
};


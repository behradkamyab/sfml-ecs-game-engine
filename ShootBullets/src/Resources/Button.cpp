#include"Button.h"


void Button::update_button(short unsigned int button_state)
{

	/*
			@return void
			Update the button color and other attributes based on the button state
*/
	switch (button_state)
	{
		case BTN_IDLE:
			m_shape_.setFillColor(m_idle_color_);
			break;
		case BTN_HOVER:
			m_shape_.setFillColor(m_hover_color_);
			m_shape_.setOutlineThickness(3);
			m_shape_.setOutlineColor(sf::Color(0, 0, 0, 100));
			break;
		case BTN_ACTIVE:
			m_shape_.setFillColor(m_active_color_);
			m_shape_.setOutlineThickness(3);
			m_shape_.setOutlineColor(sf::Color(0, 0, 0, 100));
			break;
		default:
			m_shape_.setFillColor(sf::Color::Red);
			break;
	}
}


Button::Button(float x, float y, float width, float height,
			   sf::Font* font,
			   std::string title,
			   sf::Color idleColor,
			   sf::Color hoverColor,
			   sf::Color activeColor) :
	m_font_(font),
	m_text_(*m_font_)
{

	m_button_state_ = BTN_IDLE;
	m_shape_.setPosition(sf::Vector2f({ x , y }));
	m_shape_.setSize(sf::Vector2f({ width , height }));

	m_font_ = font;
	m_text_.setFont(*font);
	m_text_.setString(title);
	m_text_.setFillColor(sf::Color::White);
	m_text_.setStyle(sf::Text::Bold);
	m_text_.setCharacterSize(18);
	m_text_.setOutlineThickness(2);
	m_text_.setOutlineColor(sf::Color::Black);
	m_text_.setOrigin({ m_text_.getLocalBounds().position.x + m_text_.getLocalBounds().size.x / 2.f + 40.f,  m_text_.getLocalBounds().position.y +
					  m_text_.getLocalBounds().size.y / 2.f - 10.f });

	m_text_.setPosition(
		{ m_shape_.getPosition().x + m_shape_.getSize().x / 2.f ,
		 m_shape_.getPosition().y + m_shape_.getSize().y / 2.f }
	); // set the text to the middle of the screen

	m_idle_color_ = idleColor;
	m_hover_color_ = hoverColor;
	m_active_color_ = activeColor;
	m_shape_.setFillColor(idleColor);


}

Button::~Button()
{

}

bool Button::is_pressed() const
{
	if (m_button_state_ == BTN_ACTIVE)
		return true;

	return false;
}

void Button::update(const sf::Vector2f mouse_pos)
{
	/*
			@return void
			update to check if there is any change in the booleans flags for 3 different states of a button
			(idl - hover - active) and check if there is collision between mouse and the button it turns the flags to true
			and also check if the mouse is pressed or not so to active the button
	*/
	m_button_state_ = BTN_IDLE;

	if (m_shape_.getGlobalBounds().contains(mouse_pos))
	{
		m_button_state_ = BTN_HOVER;
		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
			m_button_state_ = BTN_ACTIVE;

	}

	update_button(m_button_state_);
}
void Button::render(sf::RenderTarget* target)
{
	/*
			@return void
			Render the shape and the font to the window
	*/
	target->draw(m_shape_);
	target->draw(m_text_);
}


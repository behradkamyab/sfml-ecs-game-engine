#pragma once
#include <iostream>
#include <SFML/Graphics/Sprite.hpp>

#include "Component.hpp"


/// <summary>
/// Sprite component which receive texture reference to create the sprite 
/// </summary>

class CSprite : public Component
{
private:
	sf::Sprite m_sprite_;

public:
	CSprite(const sf::Texture* texture) :
		m_sprite_(*texture)
	{
		if (texture) 
			{
			 m_sprite_.setTexture(*texture);
			 }
					 else 
			{
			std::cerr << "Error: Null texture provided to CSprite!\n";
			 }
	}


	const sf::Sprite& get_sprite() const { return m_sprite_; }

	void set_texture(const sf::Texture& texture)
	{
		m_sprite_.setTexture(texture);
	}
	void set_int_rect(const sf::IntRect& int_rect)
	{
		m_sprite_.setTextureRect(int_rect);
	}
};
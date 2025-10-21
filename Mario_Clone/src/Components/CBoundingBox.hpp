#pragma once

#include <SFML/System/Vector2.hpp>

#include "Component.hpp"




class CBoundingBox : public Component
{
public:

	sf::Vector2f		size;			//Size of the bounding around the CTransform position
	sf::Vector2f		half_size;		//Center of the box
	CBoundingBox(const sf::Vector2f& size) :
		size(size),
		half_size(size.x / 2, size.y / 2)
	{
		
	}

	~CBoundingBox() = default;

};
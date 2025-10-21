#pragma once
#include <SFML/System/Vector2.hpp>

#include "Component.hpp"

/**
 * @brief Transform component that stores position and movement data.
 *
 * This component contains a 2D position (`SF::Vec2f`), velocity (`SF::Vec2f`),
 * rotation angle, and movement speed.
 */

//Todo add acceleration

class CTransform : public Component
{

public:
	sf::Vector2f		position = { 0.f ,0.f };			// position
	sf::Vector2f		velocity = { 0.f , 0.f };			// velocity (direction)
	float				angle = 0.f;							// angle (for rotating)
	float				speed;									// movement speed

	CTransform() = default;										// default ctor set everything to default values
	CTransform(const sf::Vector2f& p, const sf::Vector2f v,const float a ,const float s) :
		position(p),
		velocity(v),
		angle(a),
		speed(s)
	{

	}
	
};


#pragma once
#include <SFML/System/Vector2.hpp>

#include "Component.hpp"




class CTransform : public Component
{

public:
	sf::Vector2f		position = { 0.f ,0.f };			// position
	sf::Vector2f		prev_position = { 0.f ,0.f };		// Previous position
	sf::Vector2f		scale = { 1.f , 1.f };				// scale 
	sf::Vector2f		speed = { 0.f , 0.f };				// speed or velocity for horizontal and vertical movement
	float				angle = 0.f;							// angle (for rotating)

	CTransform() = default;										// default ctor set everything to default values
	CTransform(const sf::Vector2f& p):
	position(p){}

	CTransform(const sf::Vector2f& p, const sf::Vector2f scale) :
		position(p),
		scale(scale)
	{
	}
	CTransform(const sf::Vector2f& p, const sf::Vector2f scale, const sf::Vector2f speed ,const float a) :
		position(p),
		scale(scale),
		speed(speed),
		angle(a)

	{

	}
	
};


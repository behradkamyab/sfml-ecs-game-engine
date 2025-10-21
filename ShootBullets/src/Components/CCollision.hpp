#pragma once

#include "Component.hpp"


/**
 * @brief Collision component that defines a collision radius
 *
 * This component stores a `float` variable representing the radius of an entity's collision boundary.
 * It is used to determine interactions between entities, such as detecting collisions in the game world.
 */


class CCollision: public Component
{
public:
	float			radius = 0.f;

	CCollision() = default;
	CCollision(const float r) :
		radius(r){}
	
};
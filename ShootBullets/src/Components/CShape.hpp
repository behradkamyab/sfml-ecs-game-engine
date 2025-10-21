#pragma once
#include <SFML/Graphics/CircleShape.hpp>

#include "Component.hpp"


/**
 * @brief Shape component that stores a circular shape.
 *
 * This component contains a `sf::CircleShape` variable to store the shape and has two different constructors.
 * The first is a default constructor, and the second one receives the following parameters:
 * - `float radius`
 * - `size_t points`
 * - `const sf::Color& fill`
 * - `const sf::Color& outline`
 * - `float thickness`
 */


class CShape : public Component
{

public:
	sf::CircleShape			circle_shape;

	CShape() = default;

	CShape(float radius, size_t points, const sf::Color& fill , const sf::Color& outline , float thickness):
		circle_shape(radius,points)
	{
		circle_shape.setFillColor(fill); // fill the circle color
		circle_shape.setOutlineColor(outline); // set outline color
		circle_shape.setOutlineThickness(thickness); // set outline thickness
		circle_shape.setOrigin(sf::Vector2f({ radius, radius })); // set the origin (0 , 0) for x-axis and y-axis to the middle of the shape instead of top-left corner
	}
};
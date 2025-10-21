#pragma once

#include<SFML/Graphics.hpp>




/// <summary>
/// Delta time class used to calculate the delta time for each frame
/// </summary>
class DeltaTime
{
	sf::Clock m_clock_; // the object clock from sfml
	float m_dt_; // delta time

public:
	DeltaTime();
	~DeltaTime() = default;

	const float& get_dt();
};


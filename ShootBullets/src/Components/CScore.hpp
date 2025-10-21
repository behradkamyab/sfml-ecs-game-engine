#pragma once

#include "Component.hpp"


/**
 * @brief Score component that stores the score value of an entity
 *
 * This component stores an integer (`score`) representing the score associated with an entity.
 * It is used to track and manage the score of the entity in the game, for example, player score or enemy score.
 */


class CScore: public Component
{
public:
	int			score = 0;

	CScore() = default;
	CScore(const int s):
	score(s)
	{}
};
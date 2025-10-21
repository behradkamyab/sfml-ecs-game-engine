#pragma once

#include "Component.hpp"


/**
 * @brief Lifespan component that tracks the lifetime of an entity
 *
 * This component stores two integer values:
 * - `lifespan`: The total lifespan of the entity, in frames or time units.
 * - `remaining`: The remaining time or frames the entity is alive, initially set to the total lifespan.
 *
 * The `CLifespan` component is used to manage the duration for which an entity exists in the game world.
 * When the remaining time reaches 0, the entity is considered to be dead or expired.
 */



class CLifespan : public Component
{
public:
	int			lifespan = 0;
	int			remaining = 0;

	CLifespan() = default;
	CLifespan(const int totalLifespan):
	lifespan(totalLifespan),
	remaining(totalLifespan)
	{}
};
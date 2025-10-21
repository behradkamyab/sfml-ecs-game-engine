#pragma once

#include "Component.hpp"


/**
 * @brief Input component that stores the state of player inputs
 *
 * This component tracks the input states for various actions that a player can perform, such as movement and shooting.
 * The component stores boolean values for the following actions:
 * - `up`: Represents whether the "up" movement input (e.g., W key) is active.
 * - `left`: Represents whether the "left" movement input (e.g., A key) is active.
 * - `right`: Represents whether the "right" movement input (e.g., D key) is active.
 * - `down`: Represents whether the "down" movement input (e.g., S key) is active.
 * - `shoot`: Represents whether the player is shooting (e.g., left mouse button or fire key) is active.
 *
 * This component is useful for capturing and updating the player's input system, allowing other systems (e.g., movement or action systems)
 * to react accordingly based on the user's commands.
 */



class CInput: public Component
{
public:
	bool		up = false;
	bool		left = false;
	bool		right = false;
	bool		down = false;
	bool		shoot = false;

	CInput() = default;
};
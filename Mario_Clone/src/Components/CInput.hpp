#pragma once

#include "Component.hpp"




class CInput: public Component
{
public:
	bool		up = false;
	bool		left = false;
	bool		right = false;
	bool		down = false;
	bool		shoot = false;
	bool		can_shoot = false;
	bool		can_jump = false;
	bool		jump_held = false; // Set true whenever the jump button is currently down (for cut jump)


	float		shoot_cooldown_timer = 0.0f;   // Timer counts down
	float		shoot_cooldown_duration = 0.5f;  // How long between shots


	CInput() = default;
};
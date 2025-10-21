#pragma once


#include "Component.hpp"



class CGravity : public Component
{
public:
	float	gravity = 0.f;
	CGravity() = default;
	CGravity(const float g):
	gravity(g){}

};
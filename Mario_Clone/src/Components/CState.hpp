#pragma once

#include <string>

#include "Component.hpp"

class CState : public Component
{
public:
	std::string		state = "OnGround";
	CState() = default;
	CState(const std::string& state) : state(state){}
};




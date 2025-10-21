#pragma once

#include <stack>
#include <memory>

#include "../States/State.h"



/// <summary>
/// state manager is just a container that holds our main states like main menu , setting , game states
/// you can push new state or pop it update or render it
/// </summary>
class StateManager
{
private:
	std::stack<std::unique_ptr<State>> m_states_;



public:
	StateManager() = default;
	~StateManager();


	// Getters
	const State* get_current_state();


	void push_state(std::unique_ptr<State> state);
	void pop_state();
	void switch_state(std::unique_ptr<State> new_state);
	void end_state();
	//void set_current_state(State& state);

	void update(const float& dt);
	void render(sf::RenderTarget* target);

};



#include "StateManager.h"


StateManager::~StateManager()
{
	// after deleting the state manager the destructor ensure that all the states stored in the state manager has been removed
	while (!m_states_.empty())
		m_states_.pop();
}

const State* StateManager::get_current_state()
{

	/*
			@return State*
			return a pointer to the current state in the stack
	*/
	return  m_states_.empty() ? nullptr : m_states_.top().get();

}

void StateManager::push_state(std::unique_ptr<State> state)
{
	/*
			@return void
			add new state to the state manager stack
	*/
	m_states_.push(std::move(state));
}

void StateManager::pop_state()
{
	/*
			@return void
			check if the stack is not empty and remove the last state
	*/
	if (!m_states_.empty())
		m_states_.pop();
}


void StateManager::switch_state(std::unique_ptr<State> new_state)
{
	/*
			@return void
			check if the stack is not empty, first removed the last state and add the new to the stack
	*/
	if (!m_states_.empty())
		m_states_.pop();
	m_states_.push(std::move(new_state));
}

void StateManager::end_state()
{
	/*
			@return void
			check if the stack is not empty, end the state
	*/
	if (!m_states_.empty())
		m_states_.top()->end_state();


}


void StateManager::update(const float& dt)
{

	/*
			@return void
			check if the stack is not empty, update the current state
	*/
	if (!m_states_.empty())
	{
		m_states_.top()->update(dt);
		if (m_states_.top()->get_quit())
		{
			pop_state();
		}

	}
}

void StateManager::render(sf::RenderTarget* target)
{

	/*
			@return void
			check if the stack is not empty, render the current state
	*/
	if (!m_states_.empty())
		m_states_.top()->render(target);
}
